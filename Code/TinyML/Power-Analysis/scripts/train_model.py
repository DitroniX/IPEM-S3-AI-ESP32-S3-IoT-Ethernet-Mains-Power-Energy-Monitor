# Dave Williams, DitroniX | https://ditronix.net | TinyML Power Analysis
"""Train a two-state centroid model and encode it as real TFLite FC + Softmax.

Training estimates class centres from labelled, non-overlapping measurement
windows. This is supervised learning without backpropagation. It is deliberately
small and explainable. TensorFlow's full Python package is not required.
"""
import argparse
import csv
import hashlib
import json
import math
import re
from pathlib import Path
import statistics
import struct

FEATURES=['mean_voltage','mean_current','current_cv']
FLOORS=[10.0,.05,.02]
LABELS=['idle','running']


def encode_model(centres):
    """Return a float32 TFLite graph; class logits are negative distance + constant."""
    import flatbuffers
    import tflite as t
    b=flatbuffers.Builder(2048)
    def vector(start,values,offset=False):
        start(b,len(values))
        for value in reversed(values):
            (b.PrependUOffsetTRelative if offset else b.PrependInt32)(value)
        return b.EndVector()
    def buffer(data=b''):
        v=b.CreateByteVector(data) if data else 0
        t.BufferStart(b)
        if v:t.BufferAddData(b,v)
        return t.BufferEnd(b)
    weights=[2*x for c in centres for x in c]
    biases=[-sum(x*x for x in c) for c in centres]
    buffers=[buffer(),buffer(struct.pack('<6f',*weights)),buffer(struct.pack('<2f',*biases))]
    def tensor(name,shape,buf):
        n=b.CreateString(name);s=vector(t.TensorStartShapeVector,shape)
        t.TensorStart(b);t.TensorAddShape(b,s);t.TensorAddType(b,t.TensorType.FLOAT32)
        t.TensorAddBuffer(b,buf);t.TensorAddName(b,n);return t.TensorEnd(b)
    tensors=[tensor('normalised_features',[1,3],0),tensor('centroid_weights',[2,3],1),
             tensor('centroid_bias',[2],2),tensor('logits',[1,2],0),tensor('scores',[1,2],0)]
    t.FullyConnectedOptionsStart(b);fc=t.FullyConnectedOptionsEnd(b)
    t.SoftmaxOptionsStart(b);t.SoftmaxOptionsAddBeta(b,1.0);soft=t.SoftmaxOptionsEnd(b)
    def operator(code,inputs,outputs,kind,options):
        ins=vector(t.OperatorStartInputsVector,inputs);outs=vector(t.OperatorStartOutputsVector,outputs)
        t.OperatorStart(b);t.OperatorAddOpcodeIndex(b,code);t.OperatorAddInputs(b,ins);t.OperatorAddOutputs(b,outs)
        t.OperatorAddBuiltinOptionsType(b,kind);t.OperatorAddBuiltinOptions(b,options);return t.OperatorEnd(b)
    operators=[operator(0,[0,1,2],[3],t.BuiltinOptions.FullyConnectedOptions,fc),
               operator(1,[3],[4],t.BuiltinOptions.SoftmaxOptions,soft)]
    ts=vector(t.SubGraphStartTensorsVector,tensors,True)
    ins=vector(t.SubGraphStartInputsVector,[0]);outs=vector(t.SubGraphStartOutputsVector,[4])
    ops=vector(t.SubGraphStartOperatorsVector,operators,True)
    name=b.CreateString('IPEM two-state register-window classifier')
    t.SubGraphStart(b);t.SubGraphAddTensors(b,ts);t.SubGraphAddInputs(b,ins);t.SubGraphAddOutputs(b,outs)
    t.SubGraphAddOperators(b,ops);t.SubGraphAddName(b,name);graph=t.SubGraphEnd(b)
    codes=[]
    for value in [t.BuiltinOperator.FULLY_CONNECTED,t.BuiltinOperator.SOFTMAX]:
        t.OperatorCodeStart(b);t.OperatorCodeAddBuiltinCode(b,value);t.OperatorCodeAddDeprecatedBuiltinCode(b,value)
        t.OperatorCodeAddVersion(b,1);codes.append(t.OperatorCodeEnd(b))
    cv=vector(t.ModelStartOperatorCodesVector,codes,True)
    gv=vector(t.ModelStartSubgraphsVector,[graph],True)
    bv=vector(t.ModelStartBuffersVector,buffers,True)
    desc=b.CreateString('DitroniX.net: labelled nearest-centroid learner, not appliance identification')
    t.ModelStart(b);t.ModelAddVersion(b,3);t.ModelAddOperatorCodes(b,cv);t.ModelAddSubgraphs(b,gv)
    t.ModelAddBuffers(b,bv);t.ModelAddDescription(b,desc);model=t.ModelEnd(b)
    b.Finish(model,file_identifier=b'TFL3');return bytes(b.Output())


def rows(paths):
    result=[];sources=[]
    for path in paths:
        p=Path(path);data=p.read_bytes();sources.append({'file':p.name,'sha256':hashlib.sha256(data).hexdigest()})
        capture=json.loads(p.with_name('capture.json').read_text(encoding='utf-8'))
        sources[-1].update(session=p.parent.name,label=capture.get('label'),recording_id=capture.get('recording_id'))
        if capture.get('quality_ok') is not True:raise ValueError('Only completed, quality-checked captures may be used')
        with p.open(encoding='utf-8',newline='') as stream:
            for row in csv.DictReader(stream):
                if row['label'] not in LABELS:raise ValueError('Label must be idle or running')
                if not re.fullmatch('[0-9a-f]{8}',row['settings_id']):raise ValueError('Invalid settings identifier')
                if row['recording_id']!=capture['recording_id'] or row['settings_id']!=capture['settings_id'] or row['label']!=capture['label']:
                    raise ValueError('CSV does not match its recording manifest')
                values=[float(row[k]) for k in FEATURES]
                if not all(math.isfinite(x) and x>=0 for x in values):raise ValueError('Invalid feature')
                if not 50<=values[0]<=300:raise ValueError('Reference/scaling must give plausible mains volts')
                result.append((row['label'],values,row['settings_id'],row['recording_id']))
    if len({r[2] for r in result})!=1:raise ValueError('All recordings must use identical settings')
    for label in LABELS:
        if sum(r[0]==label for r in result)<5:raise ValueError('At least five windows per state are required')
    return result,sources


def emit(destination,mean,scale,centres,settings,trained,report):
    destination.mkdir(parents=True,exist_ok=True)
    data=encode_model(centres)
    def floats(values):
        return ','.join(format(float(x),'.9e')+'f' for x in values)
    text='''/* Dave Williams, DitroniX | https://ditronix.net
 * Generated by scripts/train_model.py. Do not edit byte values by hand.
 * Feature order: selected mean voltage, mean current, current coefficient of variation.
 * Training data and model provenance are recorded in model_report.json.
 */
#pragma once
namespace learned {
'''
    text+=f'constexpr bool TRAINED={str(trained).lower()};\nconstexpr char SETTINGS[]="{settings}";\n'
    text+=f'constexpr char MODEL_SHA256[]="{hashlib.sha256(data).hexdigest()}";\n'
    text+=f'constexpr float MEAN[3]={{{floats(mean)}}};\nconstexpr float SCALE[3]={{{floats(scale)}}};\n'
    text+='constexpr float CENTRES[2][3]={'+','.join('{'+floats(c)+'}' for c in centres)+'};\n'
    text+='alignas(16) const unsigned char MODEL[]={\n'
    text+='\n'.join('  '+','.join(f'0x{x:02x}' for x in data[i:i+16])+',' for i in range(0,len(data),16))
    text+='\n};\n}\n'
    report.update({'model_sha256':hashlib.sha256(data).hexdigest(),'model_bytes':len(data),
                   'trained':trained,'feature_order':FEATURES,'mean':mean,'scale':scale,'normalised_centres':centres,
                   'settings_id':settings,'labels':LABELS,'method':'nearest centroid encoded as float FullyConnected + Softmax',
                   'distance_limit_squared':25,'minimum_distance_gap':2,
                   'note':'Softmax scores are not calibrated confidence probabilities. Unknown gates are heuristic, not safety guarantees.'})
    (destination/'model_data.h').write_text(text,encoding='utf-8')
    (destination/'model.tflite').write_bytes(data)
    (destination/'model_report.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--train',nargs='+');p.add_argument('--evaluate',nargs='+')
    p.add_argument('--output',type=Path,default=Path(__file__).resolve().parents[1]/'include')
    p.add_argument('--untrained-template',action='store_true')
    a=p.parse_args()
    if a.untrained_template:
        emit(a.output,[240,0,0],[10,.05,.02],[[0,0,0],[0,0,0]],'',False,
             {'status':'UNTRAINED template; firmware must not classify measurements with this file'})
        return
    if not a.train or not a.evaluate:p.error('Provide separate --train and --evaluate recordings')
    train,source=rows(a.train);evaluation,eval_source=rows(a.evaluate)
    if {r[3] for r in train}&{r[3] for r in evaluation}:raise ValueError('Evaluation must use separate recording sessions')
    if train[0][2]!=evaluation[0][2]:raise ValueError('Evaluation settings differ')
    groups=[[r[1] for r in train if r[0]==label] for label in LABELS]
    raw_centres=[[statistics.mean(r[j] for r in group) for j in range(3)] for group in groups]
    mean=[statistics.mean(c[j] for c in raw_centres) for j in range(3)]
    scale=[max(FLOORS[j],math.sqrt(sum((r[1][j]-raw_centres[LABELS.index(r[0])][j])**2 for r in train)/len(train))) for j in range(3)]
    centres=[[(c[j]-mean[j])/scale[j] for j in range(3)] for c in raw_centres]
    separation=sum((centres[0][j]-centres[1][j])**2 for j in range(3))
    if separation<9:raise ValueError('Recorded states are insufficiently separated; choose a clearer task')
    confusion={label:{key:0 for key in LABELS+['unknown']} for label in LABELS}
    threshold=(raw_centres[0][1]+raw_centres[1][1])/2
    running_high=raw_centres[1][1]>raw_centres[0][1]
    baseline={label:{key:0 for key in LABELS} for label in LABELS}
    for label,raw,*_ in evaluation:
        x=[(raw[j]-mean[j])/scale[j] for j in range(3)]
        d=[sum((x[j]-c[j])**2 for j in range(3)) for c in centres]
        pred='unknown' if min(d)>25 or abs(d[0]-d[1])<2 else LABELS[int(d[1]<d[0])]
        confusion[label][pred]+=1
        simple=LABELS[int((raw[1]>threshold)==running_high)]
        baseline[label][simple]+=1
    if any(confusion[label][label]/sum(confusion[label].values())<.8 for label in LABELS):
        raise ValueError('Held-out recognition below 80% for a class; inspect recordings before deployment')
    emit(a.output,mean,scale,centres,train[0][2],True,{'training_sources':source,'evaluation_sources':eval_source,
         'training_windows':len(train),'evaluation_windows':len(evaluation),'held_out_counts':confusion,
         'current_threshold_baseline_A':threshold,'threshold_running_above':running_high,'threshold_held_out_counts':baseline,
         'status':'PC evaluation passed; physical deployment validation remains separate'})
    print(json.dumps(confusion,indent=2))


if __name__=='__main__':main()
