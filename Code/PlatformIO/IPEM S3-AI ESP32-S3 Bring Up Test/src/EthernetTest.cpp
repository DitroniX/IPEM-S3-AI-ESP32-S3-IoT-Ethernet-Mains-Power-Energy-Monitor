#include <Arduino.h>
#include <ETH.h>
#include <SPI.h>
#include <atomic>
#include <esp_task.h>
#include <ping/ping_sock.h>

#include "EthernetTest.h"
#include "BoardConfig.h"
#include "TestOutput.h"

namespace
{

// The ATM90E36A uses the global SPI object on FSPI.
SPIClass ethernetSPI(HSPI);
std::atomic<int> pingReplies{-1};

// The ping task publishes the reply count after releasing its session.
void onPingEnd(esp_ping_handle_t session, void *)
{
  uint32_t replies = 0;
  esp_ping_get_profile(session, ESP_PING_PROF_REPLY, &replies, sizeof(replies));
  esp_ping_delete_session(session);
  pingReplies.store(static_cast<int>(replies));
}
}

bool runEthernetTest()
{
  ethernetSPI.begin(EthernetClock, EthernetMiso, EthernetMosi);
  if (!ETH.begin(ETH_PHY_W5500, EthernetPhyAddress, EthernetChipSelect, EthernetInterrupt, EthernetReset, ethernetSPI))
  {
    printTestResult("W5500 Ethernet", false, "W5500 initialization failed");
    return false;
  }

  // Allow auto-negotiation and DHCP to finish before testing the gateway.
  const auto started = millis();
  while (!(ETH.linkUp() && ETH.hasIP()) && millis() - started < DhcpTimeoutMs)
    delay(100);

  if (!ETH.linkUp() || !ETH.hasIP())
  {
    printTestResult("W5500 Ethernet", false, ETH.linkUp() ? "DHCP timed out" : "no physical link");
    return false;
  }

  const IPAddress gateway = ETH.gatewayIP();
  if (gateway == IPAddress(0, 0, 0, 0))
  {
    printTestResult("W5500 Ethernet", false, "No gateway assigned to ping");
    return false;
  }

  esp_ping_config_t config = ESP_PING_DEFAULT_CONFIG();
  config.count = GatewayPingCount;
  config.interface = esp_netif_get_netif_impl_index(ETH.netif());
  ip_addr_set_ip4_u32(&config.target_addr, static_cast<uint32_t>(gateway));

  esp_ping_callbacks_t callbacks = {};
  callbacks.on_ping_end = onPingEnd;
  esp_ping_handle_t session = nullptr;
  if (esp_ping_new_session(&config, &callbacks, &session) != ESP_OK)
  {
    printTestResult("W5500 Ethernet", false, "Could not create gateway ping session");
    return false;
  }

  pingReplies.store(-1);
  if (esp_ping_start(session) != ESP_OK)
  {
    esp_ping_delete_session(session);
    printTestResult("W5500 Ethernet", false, "Could not start gateway ping");
    return false;
  }

  const auto pingStarted = millis();
  while (pingReplies.load() < 0 && millis() - pingStarted < PingTimeoutMs)
    delay(20);

  const int replies = pingReplies.load();
  if (replies < 0)
  {
    printTestResult("W5500 Ethernet", false, "gateway ping timed out");
    return false;
  }

  const bool passed = replies == static_cast<int>(GatewayPingCount);
  printTestResult("W5500 Ethernet", passed);
  Serial.printf("  IP %s | %u Mbps | Gateway %s | %d/%u replies\n",
                ETH.localIP().toString().c_str(), ETH.linkSpeed(), gateway.toString().c_str(),
                replies, static_cast<unsigned>(GatewayPingCount));
  return passed;
}
