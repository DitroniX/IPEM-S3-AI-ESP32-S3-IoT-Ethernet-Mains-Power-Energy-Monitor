#pragma once

// Bring up the link and DHCP, then require replies to both gateway pings.
bool runEthernetTest(float vdc);
bool ethernetNoPhysicalLink();
