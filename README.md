# PicoWyfyGUI

## Description

A GUI for Amiga's PicoWyfy clockport module created by Niklas Ekström (https://github.com/niklasekstrom/picowyfy). Built using NDK3.2, it uses the PicoWyfyCtl command as backend and Roadshow as the TCP/IP stack.

Built using VBCC directly on an A1200. This is the first version and only tested in my own A1200 so I don't expect to work on other models or configurations for now, feel free to adapt and open a PR to add support.

# Requirements
- PicoWyfy module
- Roadshow
-
# Usage

- Open PicoWyfyGUI from shell
- Scan networks
- Select a network and click on connect
- Enter your password, dont forget to press Enter and then click on Ok.
  - Your password gets saved locally (you will see an * next to the network if it is), so next time you click on connect you don't need to enter your password again.
- If everything goes well you should be connected to your network and have an IP assigned.
