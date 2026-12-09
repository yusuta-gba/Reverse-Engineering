#define _GNU_SOURCE
#include <iostream>
#include <string>
#include <unistd.h>
#include <linux/stat.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/syscall.h>
#include <pwd.h>
#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <linux/kernel.h>
#include <cstring>
#include <time.h>
#include <grp.h>
#include <fstream>
#include <string>
#include <unistd.h>
#include <stdlib.h>
#include <cstring>

using namespace std;


 char  p2[10];
void  searchGroup( uid_t uid)
{
	// printf(" %d ...\n", uid);
	// int uid = (int) getuid();
    enum UseCase { Z1, Z2, Z3, Z4, ende};
    enum UseCase Z = Z1;
    int i_1, i_2, i_3, i_4;
    ifstream file("/etc/group");
    string line;
    string name;
    string number;	
    if (file.is_open()) {
        while (getline(file, line)) {
         //   cout << line << endl;
	   do{
		switch(Z)
			{
			    case Z1:     
					 for(int i = 0; i<line.length(); i++)
				       {	
					
						
						if(line.at(i) == ':')
						{
							Z = Z2;
							i_1 = ++i;
							break;
						}
						else{
							name += line.at(i);
						    }
				       }
					break;
			    case Z2:
				
					if(line.at(i_1) == 'x')
					{
					  Z = Z3;
					  i_2 = ++i_1;		
					}
				         
					
					break;
			    case Z3: 
						        
						if(line.at(i_2) == ':')
						{
							Z = Z4;
							i_3 = ++i_2;	
						}
				         
					 break;
			    case Z4:
						for( int i = i_3; i<line.length(); i++)
						{	  
							  							  
							if(line.at(i) == ':')
							{
								if( uid == atoi(number.c_str())) 
								{	strcpy(p2, name.c_str());
									//*p1 = number.c_str();
									return ;
								}
								 name =   "";
							         number = "";
								 Z = ende;
								 break;
							}
							else
							    {
								 number += line.at(i);
							    }
		
						}
					break;

			    default:
				    break;	
			}

	     }while(Z != ende);
	  Z = Z1;
	}
	
        file.close();
    }
    else {
 
        cerr << "Unable to open file!" << endl;
    }
}


void   permissions(const char * file,struct stat * a, const char * optarg)
{
      char perm1[10];
       
    char temp[256]; 
    bool x = true;
 
    if(!strcmp(optarg,".."))
    {
	strcpy(temp,"../");
	strcat(temp, file);	
    }
	else  if(!strcmp(optarg, "."))
		{
			strcpy(temp, file);
		}
   else{
		strcpy(temp, optarg);
		strcat(temp, "/");
		strcat(temp, file);
         }
    	    
		if(stat(temp, a) == 0){
			mode_t perm = a->st_mode;
        		perm1[0] = (perm & S_IRUSR) ? 'r' : '-';
        		perm1[1] = (perm & S_IWUSR) ? 'w' : '-';
        		perm1[2] = (perm & S_IXUSR) ? 'x' : '-';
        		perm1[3] = (perm & S_IRGRP) ? 'r' : '-';
        		perm1[4] = (perm & S_IWGRP) ? 'w' : '-';
       			perm1[5] = (perm & S_IXGRP) ? 'x' : '-';
        		perm1[6] = (perm & S_IROTH) ? 'r' : '-';
        		perm1[7] = (perm & S_IWOTH) ? 'w' : '-';
        		perm1[8] = (perm & S_IXOTH) ? 'x' : '-';
        		perm1[9] = '\0';
         		printf("%s ", perm1);
        		return;
    				    }
    		
		
     
     
}


static void print_time(const char *field, struct statx_timestamp *ts)
{


struct tm tm;
	time_t tim;
	char buffer[100];
	int len;

	tim = ts->tv_sec;
	if (!localtime_r(&tim, &tm)) {
		perror("localtime_r");
		_exit(1);
	}
	len = strftime(buffer, 100, "%b %-d %H:%M", &tm);
	if (len == 0) {
		perror("strftime");
		_exit(1);
	}
	if (len == 0) {
		perror("strftime2");
		_exit(1);
	}
	fwrite(buffer, 1, len, stdout);
     

}



int main( int argc, char * argv[])
{
	
   struct dirent * ld;
   char * buf;
   int atflag;
   int max = 0;
   struct statx statbuf;
   struct passwd * user;
   struct group * group;
   struct statx_timestamp atime2; 
   struct stat a;	
   atflag &= ~AT_STATX_SYNC_TYPE;
   atflag |= AT_STATX_FORCE_SYNC;
	if(argc == 1)
	{  
	    	DIR * d = opendir(".");
	    	int fd = dirfd(d);
	    	while((ld = readdir(d)) != NULL)
				{	
					const char * fileNameString =  ld->d_name;  	
					int gd = openat(AT_FDCWD,fileNameString, O_RDONLY | O_CLOEXEC);
					int ret = statx(fd,ld->d_name,atflag,STATX_ALL ,&statbuf);
					close(gd);
					printf("%s ", fileNameString);
				}
	}
else
{
   int opt;
	while((opt = getopt(argc, argv, "l:")))
        {
		switch(opt){
				case 'l':
	    				DIR * d = opendir(optarg);
	    				int fd = dirfd(d);
	    			while((ld = readdir(d)) != NULL)
					   {	
						const char * fileNameString =  ld->d_name;  	
						int gd = openat(AT_FDCWD,fileNameString, O_RDONLY | O_CLOEXEC);
						int ret = statx(fd,ld->d_name,atflag,STATX_ALL ,&statbuf);
						close(gd);
						user = getpwuid(statbuf.stx_uid);
						// group  = getgrgid(statbuf.stx_gid); 	
						pid_t x = statbuf.stx_gid;
						int q = (int) x;
					//	printf(" %d \n", q);
						searchGroup(q);
						struct timespec ts;
        				        atime2 = statbuf.stx_atime;
						const char * field;
						permissions(fileNameString,&a,optarg);			
						char  temp[256];
						snprintf(temp,sizeof(temp), " %s %s\0", user->pw_name, p2);
						int len = 0;
						do{
                            len++;
		          		  }
			  			while(temp[len] != '\0');
						if( max < len)
							max = len;
						int offset = max - len;
						for(int i = 0; i<offset; i++)
						{
							temp[len+i] = ' ';
						}
						printf(" %s ", temp);
						char * temp2;
						if(statbuf.stx_size < 10)
						{
							printf("%llu          ", (unsigned long long) statbuf.stx_size);
						}
						
					      else if( statbuf.stx_size < 100)
						{
							printf("%llu         ", (unsigned long long) statbuf.stx_size);
						}
					      else if( statbuf.stx_size < 1000)
					        {
							printf("%llu        ", (unsigned long long) statbuf.stx_size);
						}
					      else if( statbuf.stx_size < 10000)
						{
							printf("%llu       ", (unsigned long long) statbuf.stx_size);	
						}
					      else if( statbuf.stx_size < 100000)
						{
							printf("%llu      ", (unsigned long long) statbuf.stx_size);
						}
					      else if( statbuf.stx_size < 1000000)
						{
							printf("%llu     ", (unsigned long long) statbuf.stx_size);
						}
					      else if( statbuf.stx_size < 1000000)
						{
							printf("%llu    ", (unsigned long long) statbuf.stx_size);
						}
					      else if( statbuf.stx_size < 10000000)
						{
							printf("%llu    ", (unsigned long long) statbuf.stx_size);
						}
					       else if( statbuf.stx_size < 100000000)
						{
							printf("%llu   ", (unsigned long long) statbuf.stx_size);
						}
						else 
						{
							printf("%llu ", (unsigned long long) statbuf.stx_size);
						}					
						print_time(field,&atime2);
						printf(" %s", fileNameString); 
						printf("\n");					
					}  	
					break;
		//		default:
		//			printf("ERROR\n");
		//			break;
			   }
				break;
	}
}
	return 1;

}
