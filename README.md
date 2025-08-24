# samp-ip-info

[![sampctl](https://img.shields.io/badge/sampctl-samp--ip--info-2f2f2f.svg?style=for-the-badge)](https://github.com/Katzu09/samp-ip-info)

## Installation

Simply install to your project:

```bash
sampctl package install Katzu09/samp-ip-info
```

Include in your code and begin using the library:

```pawn
#include <samp-ip-info>
```

## Example
```pawn
#include <a_samp>
#include <samp-ip-info>

main() {}

public OnPlayerConnect(playerid)
{
    if (IsPlayerNPC(playerid)) return 1;

    new ip[16];
    GetPlayerIp(playerid, ip, sizeof ip);

    if (!strcmp(ip, "127.0.0.1")) return 1;

    GetIPInfo(playerid, ip);
    return 1;
}

public OnPlayerIPInfo(playerid, city[], country[])
{
    new name[MAX_PLAYER_NAME+1];
    GetPlayerName(playerid, name, sizeof name);

    new msg[144];
    format(msg, sizeof msg, "%s incoming from %s, %s!", name, city, country);
    SendClientMessageToAll(-1, msg);
    return 1;
}
```
To test, simply run the package:

```bash
sampctl package run
```
