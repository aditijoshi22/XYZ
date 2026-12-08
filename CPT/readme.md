# Assignment 2 â€“ Small Computer Networks

Cisco Packet Tracer + Windows CMD | Single physical PC

## 1. Wired network

Devices: 4 PCs, 1 Cisco 2960 switch.
Cable: Copper Straight-Through.

| PC | Switch port | IP address | Subnet mask |
|---|---|---|---|
| PC0 | Fa0/1 | 192.168.1.1 | 255.255.255.0 |
| PC1 | Fa0/2 | 192.168.1.2 | 255.255.255.0 |
| PC2 | Fa0/3 | 192.168.1.3 | 255.255.255.0 |
| PC3 | Fa0/4 | 192.168.1.4 | 255.255.255.0 |

PC â†’ Desktop â†’ IP Configuration â†’ Static. Leave gateway and DNS blank.
Wait for green links. PC0 â†’ Desktop â†’ Command Prompt:

```cmd
ping 192.168.1.2
ping 192.168.1.3
ping 192.168.1.4
```

## 2. Switch configuration and port assignment

Switch0 â†’ CLI â†’ Enter. Verify actual cable ports before using the interface range.

```text
enable
configure terminal
hostname S1
vlan 10
name CN_LAB
exit
interface range fa0/1 - 4
switchport mode access
switchport access vlan 10
no shutdown
exit
interface vlan 10
ip address 192.168.1.100 255.255.255.0
no shutdown
exit
end
show vlan brief
show ip interface brief
show mac address-table
write memory
```

Expected: VLAN 10 contains Fa0/1â€“4; VLAN 10 interface is up/up after links settle.
From PC0:

```cmd
ping 192.168.1.2
ping 192.168.1.3
ping 192.168.1.4
ping 192.168.1.100
```

## 3. Wireless network

Add 2 Laptop-PT devices and 1 Access Point-PT in empty workspace. No cables needed.

1. Access Point â†’ Config â†’ Port 1 (wireless interface).
2. Port Status: On; SSID: CN_LAB; Channel: 6; Authentication: Disabled (isolated simulation only).
3. Laptop â†’ Physical â†’ power off â†’ remove Ethernet module â†’ insert WPC300N â†’ power on. Repeat for both laptops if needed.
4. Laptop â†’ Desktop â†’ PC Wireless â†’ Connect â†’ CN_LAB â†’ Connect.
5. Laptop â†’ Desktop â†’ IP Configuration â†’ Wireless0 (if shown) â†’ Static.

| Device | IP address | Subnet mask |
|---|---|---|
| Laptop0 | 192.168.2.1 | 255.255.255.0 |
| Laptop1 | 192.168.2.2 | 255.255.255.0 |

Leave gateway and DNS blank. From Laptop0 Command Prompt:

```cmd
ping 192.168.2.2
```

From Laptop1:

```cmd
ping 192.168.2.1
```

## 4. Router configuration

Add 1 Cisco 1941 router and 2 PCs in empty workspace. Keep previous networks separate.
Use Copper Cross-Over or Automatically Choose Connection Type.

| Device | Router port | IP address | Default gateway |
|---|---|---|---|
| PC4 (FastEthernet0) | G0/0 | 192.168.10.2 | 192.168.10.1 |
| PC5 (FastEthernet0) | G0/1 | 192.168.20.2 | 192.168.20.1 |

Subnet mask for both: 255.255.255.0. DNS blank.
Router â†’ CLI. If initial configuration dialog appears, type `no` and press Enter.

```text
enable
configure terminal
hostname R1
interface g0/0
ip address 192.168.10.1 255.255.255.0
no shutdown
exit
interface g0/1
ip address 192.168.20.1 255.255.255.0
no shutdown
exit
end
show ip interface brief
show ip route
write memory
```

Expected: both interfaces up/up; connected routes 192.168.10.0/24 and 192.168.20.0/24. No static routing, RIP or OSPF required.

PC4 â†’ Desktop â†’ Command Prompt:

```cmd
ping 192.168.10.1
ping 192.168.20.1
ping 192.168.20.2
tracert 192.168.20.2
```

PC5:

```cmd
ping 192.168.10.2
```

Save Packet Tracer file using Ctrl+S.

## 5. Networking commands (actual Windows CMD)

Win+R â†’ cmd â†’ Enter. Execute one at a time.

| Command | Purpose |
|---|---|
| `ipconfig` | IP address, subnet mask, gateway |
| `ipconfig /all` | Detailed configuration and MAC address |
| `ping 127.0.0.1` | Test local TCP/IP stack |
| `ping 192.168.0.1` | Test router (replace with actual gateway) |
| `ping google.com` | Test remote connectivity |
| `pathping google.com` | Path and packet loss statistics |
| `arp -a` | IP-to-MAC mapping |
| `netstat -an` | Connections and listening ports |
| `nbtstat -n` | Local NetBIOS names |
| `nbtstat -c` | NetBIOS name cache |
| `nslookup google.com` | DNS lookup |
| `route print` | Routing table |
| `tracert google.com` | Intermediate routers |
| `nmap --version` | Check Nmap installation |
| `nmap 127.0.0.1` | Scan own computer ports |

Nmap requires installation: https://nmap.org/download.html
Internet commands need connectivity; pathping can take several minutes. NetBIOS may be disabled. Linux equivalents: `ifconfig` (or `ip addr`) and `traceroute`.

## 6. Quick troubleshooting

- Red router links: check `no shutdown`, cable and interface names.
- Amber switch links: wait for forwarding state.
- First ping fails: repeat after ARP resolution.
- Ping still fails: verify IP, mask, VLAN membership and gateway (for router topology).
- Wireless SSID missing: check wireless module, power, AP port status and refresh.
- CLI invalid command: check current mode; `end` returns to privileged EXEC mode.
- `show running-config` displays current configuration.
- `write memory` saves device configuration; Ctrl+S saves the .pkt file.

## 7. Cable preparation / viva

T568B order: White-Orange, Orange, White-Green, Blue, White-Blue, Green, White-Brown, Brown.
Straight-through: same standard at both ends. Strip, arrange, insert, crimp, test.
Physical cable crimping and physical LAN card installation require hardware; Packet Tracer only simulates network setup.

## Final checklist

- [ ] Wired topology and successful ping
- [ ] VLAN 10 and switch management IP verified
- [ ] Wireless association and successful ping
- [ ] Router interfaces up/up and cross-network ping
- [ ] Windows networking commands executed
- [ ] Packet Tracer file saved

Note: Device names and interface labels can vary by Packet Tracer version. These are the configurations from the walkthrough, not a live verification of your saved .pkt file.