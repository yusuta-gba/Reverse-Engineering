 ![hippo](https://github.com/yusuta-gba/Reverse-Engineering/blob/main/image.png)
# Reverse-Engineering
The ls Binary is simply reconstructed. There is a C++ Code:
Furthermore, The orginal ls binary is modified, so it can redirect its output to the loopback address 127.0.0:8080. 
In order to read the output, you have to execute netcat command.
nc -lvv 8080
<li>  This Binary works on Arch Linux <a href=https://github.com/yusuta-gba/Reverse-Engineering/blob/main/ls.cpp>ls-Binary</a></li>
The mv Binary can be reconstructed, there is a paper about that:
<li>  mv & touch Binary  <a href=https://github.com/yusuta-gba/Reverse-Engineering/blob/main/Extension_PACK_Paper.pdf/>C++ and Assembly-Code</a></li>



