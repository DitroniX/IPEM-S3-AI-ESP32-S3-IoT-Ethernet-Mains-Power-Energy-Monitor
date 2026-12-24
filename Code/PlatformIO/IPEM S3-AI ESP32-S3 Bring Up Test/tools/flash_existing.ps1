<#
.SYNOPSIS
Reflash an existing IPEM S3-AI factory image without compiling the firmware.

.DESCRIPTION
Windows PowerShell helper for this project's Flash Existing Build task.
Build the esp32s3 environment once before using it. The script writes the
existing .pio/build/esp32s3/firmware.factory.bin at address 0x0 using esptool,
then opens PlatformIO's serial monitor only if flashing succeeds.
It does not rebuild or check whether source files are newer than the image.

.NOTES
Requires PlatformIO Core and an esptool version supporting write-flash, found
on PATH or in the default user PlatformIO Python environment. The optional
VS Code PowerShell editing extension is not required to run this script.

Port selection uses the first upload_port or monitor_port assignment found
in platformio.ini. This is a simple single-environment parser, not full INI
resolution: it does not resolve inheritance or select among environments.
Without a configured port, discovery uses description-based heuristics to
filter Bluetooth entries and prefer USB serial devices. It prompts if more
than one candidate remains. Check the displayed port before proceeding;
these heuristics are not hardware identity validation.

This helper stops ALL running PlatformIO device-monitor processes, including
monitors for other projects. Close other third-party monitors yourself.
It assumes ESP32-S3, environment esp32s3, a merged factory image at 0x0,
921600 upload baud and 115200 monitor baud. Review these assumptions before
adapting it to another project. It handles one board per invocation and does
not follow a port that re-enumerates under a different COM number.

.EXAMPLE
Use the Flash Existing Build status-bar button after building this project.
The button is supplied by the optional Simple Task Buttons VS Code extension;
the task can also be selected through VS Code's Run Task command.
#>
param()

$ErrorActionPreference = 'Stop'

$projectRoot = Split-Path -Parent $PSScriptRoot
$environment = 'esp32s3'
$factoryImage = Join-Path $projectRoot ".pio\build\$environment\firmware.factory.bin"
$platformioIni = Join-Path $projectRoot 'platformio.ini'

if (-not (Test-Path -LiteralPath $factoryImage)) {
    throw "Existing factory image not found: $factoryImage. Build the project once before using this task."
}

# Release the serial port if PlatformIO's monitor is still running from the
# previous board. This allows the same button to be used repeatedly.
Get-CimInstance Win32_Process |
    Where-Object { $_.CommandLine -and $_.CommandLine -match '(?i)(platformio|pio).*device\s+monitor' } |
    ForEach-Object {
        Write-Host "Stopping PlatformIO serial monitor (PID $($_.ProcessId))"
        Stop-Process -Id $_.ProcessId -Force -ErrorAction SilentlyContinue
    }
Start-Sleep -Milliseconds 300

$configuredPort = $null
if (Test-Path -LiteralPath $platformioIni) {
    $portLine = Select-String -LiteralPath $platformioIni -Pattern '^\s*(upload_port|monitor_port)\s*=\s*(\S+)' | Select-Object -First 1
    if ($portLine) {
        $configuredPort = $portLine.Matches[0].Groups[2].Value
    }
}

if ($configuredPort) {
    $port = $configuredPort
} else {
    $platformioCommand = Get-Command pio -ErrorAction SilentlyContinue
    if ($platformioCommand) {
        $platformio = $platformioCommand.Source
    } else {
        $platformio = Join-Path $env:USERPROFILE '.platformio\penv\Scripts\platformio.exe'
    }

    if (-not (Test-Path -LiteralPath $platformio) -and -not $platformioCommand) {
        throw 'PlatformIO executable was not found; set upload_port in platformio.ini or add PlatformIO to PATH.'
    }

    $deviceLines = @(& $platformio device list 2>$null)
    # Bluetooth creates many virtual COM ports. Ignore those and prefer
    # physical USB serial adapters used by ESP32 boards.
    $usbLines = $deviceLines | Where-Object {
        $_ -and $_ -notmatch '(?i)bluetooth|standard serial over bluetooth'
    }
    $preferredLines = $usbLines | Where-Object {
        $_ -match '(?i)USB|CH34|CH340|CP210|FTDI|Espressif|Silicon Labs|UART|SERIAL'
    }
    if ($preferredLines) {
        $usbLines = $preferredLines
    }
    $ports = @([regex]::Matches(($usbLines -join "`n"), '\bCOM\d+\b') |
        ForEach-Object Value |
        Select-Object -Unique)

    if ($ports.Count -eq 1) {
        $port = $ports[0]
    } elseif ($ports.Count -gt 1) {
        $port = Read-Host ("Multiple serial ports found ({0}). Enter the port to flash" -f ($ports -join ', '))
    } else {
        throw 'No serial port detected. Connect the board or set upload_port in platformio.ini.'
    }
}

$esptoolCommand = Get-Command esptool.exe -ErrorAction SilentlyContinue
if ($esptoolCommand) {
    $esptool = $esptoolCommand.Source
} else {
    $esptool = Join-Path $env:USERPROFILE '.platformio\penv\Scripts\esptool.exe'
}

if (-not (Test-Path -LiteralPath $esptool) -and -not $esptoolCommand) {
    throw 'esptool was not found in PATH or the PlatformIO virtual environment.'
}

if (-not $platformio) {
    $platformioCommand = Get-Command pio -ErrorAction SilentlyContinue
    $platformio = if ($platformioCommand) { $platformioCommand.Source } else {
        Join-Path $env:USERPROFILE '.platformio\penv\Scripts\platformio.exe'
    }
}
if (-not (Test-Path -LiteralPath $platformio) -and -not (Get-Command pio -ErrorAction SilentlyContinue)) {
    throw 'PlatformIO executable was not found; cannot start the serial monitor.'
}

Write-Host "Flashing existing image: $factoryImage"
Write-Host "Port: $port"
& $esptool --chip esp32s3 --port $port --baud 921600 write-flash 0x0 $factoryImage
$flashExitCode = $LASTEXITCODE
if ($flashExitCode -eq 0) {
    Write-Host "Starting integrated serial monitor on $port (stop this task or click Flash Existing Build for the next board)."
    & $platformio device monitor --port $port --baud 115200
}
exit $flashExitCode
