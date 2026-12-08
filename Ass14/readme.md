Assignment 14 — Packet Analysis Using Wireshark
Aim
Analyze packet formats of Ethernet, IP, TCP and UDP using Wireshark/Fiddler in peer-to-peer mode for wired and wireless networks.
Requirements
Windows CMD, Wireshark with Npcap, and a network connection. No new C++ program is required.
1. Start capture
1. Open CMD and run ipconfig. Note your IPv4 address and default gateway.
2. Open Wireshark.
3. Double-click Wi-Fi for wireless traffic or Ethernet for wired traffic.
4. Keep the capture running while executing the commands below.
2. Generate traffic in CMD
ipconfig
ping 192.168.0.1
curl -4 http://example.com
nslookup google.com
Replace 192.168.0.1 with your actual default gateway. Curl requires connectivity to the website; nslookup normally generates UDP DNS traffic. Stop capture using the red stop button.
3. Ethernet analysis
Filter: eth

Select a packet and expand Ethernet II.
Field	Size	Purpose
Destination MAC	6 bytes	Destination on local link
Source MAC	6 bytes	Sender on local link
EtherType	2 bytes	Upper-layer protocol
Payload	46–1500 bytes	Data including padding
FCS	4 bytes	CRC-32 error detection


Format: Destination MAC → Source MAC → EtherType → Payload → FCS.
Standard untagged header: 14 bytes. OSI layer: Data Link (2).
EtherType: IPv4 = 0x0800, ARP = 0x0806, IPv6 = 0x86DD.
FCS is often not captured by Wireshark.
4. IPv4 analysis
Filter: ip

Select a packet and expand Internet Protocol Version 4.
Field	Size	Purpose
Version	4 bits	IP version
IHL	4 bits	Header length in 32-bit words
DSCP/ECN	8 bits	Traffic handling and congestion
Total Length	16 bits	Header + data
Identification	16 bits	Fragment identification
Flags	3 bits	Fragmentation control
Fragment Offset	13 bits	Fragment position
TTL	8 bits	Limits packet lifetime
Protocol	8 bits	Upper-layer protocol
Header Checksum	16 bits	Header error detection
Source IP	32 bits	Sender IP
Destination IP	32 bits	Receiver IP
Options and padding	Variable	Optional information


Header: 20–60 bytes. OSI layer: Network (3).
Protocol numbers: ICMP = 1, TCP = 6, UDP = 17, OSPF = 89.
TTL normally decreases by one at each router.
5. TCP analysis
Filter: tcp or tcp.port == 80

Select a packet and expand Transmission Control Protocol.
Field	Purpose
Source Port (16 bits)	Sender application port
Destination Port (16 bits)	Receiver application port
Sequence Number (32 bits)	Byte position
Acknowledgment Number (32 bits)	Next expected byte
Data Offset (4 bits)	Header length
Reserved and Flags	Connection control
Window Size (16 bits)	Flow control
Checksum (16 bits)	Error detection
Urgent Pointer (16 bits)	Urgent data indication
Options and padding	Optional information


Header: 20–60 bytes. OSI layer: Transport (4).
TCP is connection-oriented and provides reliable, ordered byte-stream delivery.
Flags: SYN (establish), ACK (acknowledge), FIN (close), RST (reset), PSH (prompt delivery), URG (urgent pointer valid).
Three-way handshake
Client                     Server
  | -------- SYN ---------> |
  | <----- SYN + ACK ------ |
  | -------- ACK ---------> |
       Connection established
Filter tcp.flags.syn == 1 to find SYN and SYN-ACK. Return to tcp or isolate the same connection using tcp.stream == N (replace N with its stream index) to see the final ACK.
6. UDP analysis
Filter: udp or udp.port == 53

Select a DNS packet and expand User Datagram Protocol.
Field	Size	Purpose
Source Port	2 bytes	Sender port
Destination Port	2 bytes	Receiver port
Length	2 bytes	Header + data
Checksum	2 bytes	Error detection


Header: 8 bytes. OSI layer: Transport (4).
UDP is connectionless and has no built-in handshake, ACK or retransmission.
7. Peer-to-peer demonstration on one laptop
1. Select Adapter for loopback traffic capture in Wireshark.
2. Reuse Assignment 10 TCP Hello and Assignment 5 UDP One Bit ARQ programs separately.
3. If compilation is needed, use two CMD windows in the respective source directory:
g++ server.cpp -o server -lws2_32
g++ client.cpp -o client -lws2_32
4. Start server.exe first, then client.exe in another CMD window. Enter messages. For Assignment 5 choose a loss mode on the server.
5. Apply tcp.port == 5000 for TCP or udp.port == 5000 for UDP.
6. Expand IP and transport headers and inspect payloads. Both IP addresses are 127.0.0.1.
Loopback demonstrates two communicating processes, not physical wired/wireless peer-to-peer traffic. It does not provide genuine Ethernet MAC headers.
8. Actual wired and wireless demonstration
- Wired: connect two computers through Ethernet or a switch, configure compatible IP addresses, select Ethernet in Wireshark.
- Wireless: connect two computers to the same Wi-Fi network, select Wi-Fi in Wireshark.
- Run the server on one computer and client on the other. Replace the client's 127.0.0.1 with the server's actual IPv4 address. Ensure the firewall permits the lab application.
- Repeat TCP and UDP captures. Wi-Fi drivers may expose Ethernet-style headers rather than native 802.11 headers.
- With only one laptop, capture traffic to the gateway and Internet for physical-interface analysis, and use loopback separately. A complete two-machine demonstration requires another computer.
9. Quick filter reference
Filter	Purpose
eth	Ethernet
ip	IPv4
tcp	TCP
udp	UDP
icmp	Ping
arp	Address resolution
dns	DNS
tcp.port == 80	HTTP over TCP
udp.port == 53	UDP DNS
tcp.flags.syn == 1	SYN and SYN-ACK
tcp.port == 5000	TCP lab program
udp.port == 5000	UDP lab program
tcp.port == 5000 || udp.port == 5000	Both lab protocols


10. Quick comparison
Protocol	Layer	Header size	Addressing	Data unit
Ethernet	2	14 B (untagged)	MAC	Frame
IPv4	3	20–60 B	IP	Packet
TCP	4	20–60 B	Port	Segment
UDP	4	8 B	Port	Datagram


Encapsulation: Ethernet header → IP header → TCP/UDP header → Data → Ethernet FCS.
11. Save captures
File → Save As. Suggested filenames:
- Assignment14_WiFi.pcapng
- Assignment14_Ethernet.pcapng (if wired capture performed)
- Assignment14_Loopback.pcapng
12. Explain to the external examiner
In this assignment, I selected a network interface in Wireshark and generated traffic using ping, curl and nslookup. I applied Ethernet, IP, TCP and UDP filters and analyzed their header fields. Ethernet uses MAC addresses, IP uses logical addresses, and TCP and UDP use port numbers. I demonstrated the TCP three-way handshake and UDP connectionless communication. I also reused client-server programs to capture application traffic. I can demonstrate physical wired and wireless communication when two networked computers are available.
13. Viva questions
Question	Answer
What is Wireshark?	Packet capture and analysis tool.
MAC address size?	48 bits (6 bytes).
IPv4 address size?	32 bits.
IPv6 address size?	128 bits.
Port number size?	16 bits.
Ethernet header size?	14 bytes without VLAN tags.
Minimum IPv4 header?	20 bytes.
Minimum TCP header?	20 bytes.
UDP header?	8 bytes.
What is FCS?	Frame Check Sequence, using CRC-32 in Ethernet.
What is TTL?	Limits IP packet lifetime.
TCP protocol number?	6.
UDP protocol number?	17.
ICMP protocol number?	1.
DNS port?	53.
HTTP port?	80.
HTTPS port?	443.
TCP handshake?	SYN, SYN-ACK, ACK.
Which is reliable?	TCP.
Which is connectionless?	UDP.
Which protocol does ping use?	ICMP.
What is encapsulation?	Adding protocol headers at different layers.
Loopback address?	127.0.0.1.


Conclusion
Ethernet, IPv4, TCP and UDP headers can be captured and analyzed using Wireshark. Verify the actual packets and record observed values during execution.