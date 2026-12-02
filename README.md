Compiling methods

Bandwidth calc
--------------
>gcc -Wall -O2 -o pps calc.c



Bandwidth
---------
>gcc bandwidth_pps_all.c -o bandwidth.exe -lws2_32 -O3


supported protocols 
-------------------
1.udp
2.tcp
3.ipinip
4.etherip
5.gre
6.ospf
7.eigrp
8.igp
9.egp
10.cbt
11.vrrp
12.icmp

using with on cmd > i.e., bandwidth.exe udp
