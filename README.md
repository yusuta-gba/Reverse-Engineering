 ![hippo](https://github.com/yusuta-gba/Reverse-Engineering/blob/main/image.png)
# Reverse-Engineering
<br> The ls Binary is simply reconstructed. There is a C++ Code: </br>
<li>  This Binary works on Arch Linux <a href=https://github.com/yusuta-gba/Reverse-Engineering/blob/main/ls.cpp>ls-Binary</a></li>
<br> Furthermore, the orginal ls binary is modified, so it can redirect its output to the loopback address 127.0.0.1:8080. </br> 
<br> In order to read the output, you have to execute the netcat command. </br>
<br> nc -lvv 8080 </br>

The mv Binary can be reconstructed, there is a paper about that:
<li>  mv & touch Binary  <a href=https://github.com/yusuta-gba/Reverse-Engineering/blob/main/Extension_PACK_Paper.pdf/>C++ and Assembly-Code</a></li>



