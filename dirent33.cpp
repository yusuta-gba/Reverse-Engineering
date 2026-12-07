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
using namespace std;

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
				//	printf(" argv[1] = %s ,optarg = %s, counter = %d \n", argv[1], optarg, argc);  
	    				    DIR * d = opendir(optarg);
	    				    int fd = dirfd(d);
	    				    while((ld = readdir(d)) != NULL)
					   {	
						const char * fileNameString =  ld->d_name;  	
						int gd = openat(AT_FDCWD,fileNameString, O_RDONLY | O_CLOEXEC);
						int ret = statx(fd,ld->d_name,atflag,STATX_ALL ,&statbuf);
						close(gd);
						user = getpwuid(statbuf.stx_uid);
						group  = getgrgid(statbuf.stx_gid); 	
						struct timespec ts;
        					atime2 = statbuf.stx_atime;
						const char * field;
						permissions(fileNameString,&a,optarg);			
						char  temp[256];
						snprintf(temp,sizeof(temp), " %s %s\0", user->pw_name, group->gr_name);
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
