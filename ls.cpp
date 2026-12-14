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
#include <queue>
#include <cerrno>
#include <iomanip>
#include <filesystem>
using namespace std;
namespace fs = filesystem;
int max2 = 0;
char p2[26];
char buffer2[100];
char buffer[100];
int ll = 0;
int counter = 0;
int counter2 = 0;
int counter3 = 0;
int counter5 = 0;
int parameter = 0;
queue<int> * SubFolder;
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
								{	//strcpy(p2, name.c_str());
									//*p1 = number.c_str();
									for(int i = 0; i<name.length(); i++)
									{
										p2[i] = name.at(i);
									}
										p2[name.length()] = '\0';
										ll = name.length();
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


void   permissions(const char * file,struct stat * a, const char * optarg, queue<string> * permission_box )
{
      char perm1[10];
       
    char temp[256]; 
    struct dirent * ld;
    struct stat * b; 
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
			if( (perm & S_IFMT ) == S_IFDIR)
			{                       
		//		printf("IT IS A DIRECTORY  %s\n", temp+1);
					DIR * d = opendir(temp+1);
	    		//		int fd = dirfd(d);
					if( d != NULL)
					{
	    			while((ld = readdir(d)) != NULL)
					   {
					//	const char * fileName = ld->d_name;
								//	printf(" %--> %s\n", ld->d_name);	
									if (stat(ld->d_name,b)) {
        							//		 cout << ld->d_name << " is a Sub directory.\n";
										if((b->st_mode & S_IFMT) == S_IFDIR)
										{ 	counter3++;      }
    									} 
        								
					   }
				        }
			
			SubFolder->push(counter3);
			int counter4 = counter3;
		
			while(counter4 >= 10)
			{
				counter4 = counter4 / 10;
				counter5++;
			}
			counter5++;
	//		printf("counter = %d, counter2 = %d\n", counter4, counter5);
			counter3 = 0;
			if(counter5 > parameter)
				parameter = counter5;
			counter5=0;			
		//	permission_box->push(perm1);
         	//	printf("%s ", perm1);
        	//	return;
    				    }
    			permission_box->push(perm1);
                       	
			    }
		return;


}
static void print_time(const char *field, struct statx_timestamp *ts, queue<string> * time_box)
{


struct tm tm;
	time_t tim;
//	char buffer[100];
	int len;

	tim = ts->tv_sec;
	if (!localtime_r(&tim, &tm)) {
		perror("localtime_r");
		_exit(1);
	}
	len = strftime(buffer, 100, "%b %-d %H:%M \0", &tm);
	if (len == 0) {
		perror("strftime");
		_exit(1);
	}
	if (len == 0) {
		perror("strftime2");
		_exit(1);
	}
	bool flag = false;
	do{
	    if( flag == false)
	    {	
	    	switch(buffer[counter] )
		{
			case 48:  buffer2[counter2] = buffer[counter];
				  if(buffer[counter+1] == ' ')
				  {	buffer2[counter2+1] = ' ';
					counter2 = counter2 + 1;
				
				  }
				  	flag = true;	 
				  break;
			case 49:  buffer2[counter2] = buffer[counter];
				  if(buffer[counter+1] == ' ')
				  {	buffer2[counter2+1] = ' ';
					counter2 = counter2 + 1;
				  }
				  	flag = true;
				  break;
			case 50:  buffer2[counter2] = buffer[counter];
				  if(buffer[counter+1] == ' ')
				  {	buffer2[counter2+1] = ' ';
					counter2 = counter2 + 1;
						  
				  }
				       	flag = true;   
				  break;
			case 51:  buffer2[counter2] = buffer[counter];
				  if(buffer[counter+1] == ' ')
				  {	buffer2[counter2+1] = ' ';
					counter2 = counter2 + 1;
				  }  
					flag = true;
				  break;
			case 52:  buffer2[counter2] = buffer[counter];
				  if(buffer[counter+1] == ' ')
				  {	buffer2[counter2+1] = ' ';
					counter2 = counter2 + 1;
				  }
					flag = true;
				  break;
			case 53:  buffer2[counter2] = buffer[counter];
				  if(buffer[counter+1] == ' ')
				  {	buffer2[counter2+1] = ' ';
					counter2 = counter2 + 1;
				  }
					flag = true;
				  break;
			case 54:  buffer2[counter2] = buffer[counter];
				  if(buffer[counter+1] == ' ')
				  {	buffer2[counter2+1] = ' ';
					counter2 = counter2 + 1;
				  }
					flag = true;
				  break;
			case 55:  buffer2[counter2] = buffer[counter];
				  if(buffer[counter+1] == ' ')
				  {	buffer2[counter2+1] = ' ';
					counter2 = counter2 + 1;
					flag = true;
				  }
				  break;
			case 56:  buffer2[counter2] = buffer[counter];
				  if(buffer[counter+1] == ' ')
				  {	buffer2[counter2+1] = ' ';
					counter2 = counter2 + 1;
				  }
					flag = true;
				  break;
			case 57:  
				  buffer2[counter2] = buffer[counter];
				  if(buffer[counter+1] == ' ')
				  {	buffer2[counter2+1] = ' ';
					counter2 = counter2 + 1;
				  }
				      flag = true;
				  break;
			default:
				  
				  buffer2[counter2] = buffer[counter];
			//	  printf(" 1: %c 2: %c Zaehler %d  \n", buffer[counter], buffer2[counter], counter); 
				// counter++;
			//	buffer2[i] = buffer[i];
			//	;
			//		flag = false;		
                   	//			break;
		} 

              }
	     else{
		   buffer2[counter2] = buffer[counter];
		 
		 }  
		counter++;
		counter2++;	
	  } while(buffer[counter] != '\0');  
	counter = 0;
        counter2 = 0; 
	time_box->push(buffer2);
//	fwrite(buffer, 1, len, stdout);
     

}



int main( int argc, char * argv[])
{
 //  dataSet * ds
 //  list<dataSet> chainedDataSet;	
   struct dirent * ld;
   char * buf;
   //int atflag;
   int max = 0;
   struct statx statbuf;
   struct passwd * user;
   struct group * group;
   struct statx_timestamp atime2; 
   struct stat a;	
   int atflag;
   atflag &= ~AT_STATX_SYNC_TYPE;
   atflag |= AT_STATX_FORCE_SYNC;

   queue<string> * permission_box = new queue<string>();
   queue<string> * user_box = new queue<string>();
   queue<string> * group_box = new queue<string>();
   queue<string> *  time_box  = new queue<string>();
   queue<string> * fileSize_box = new queue<string>();
   queue<string> * name_box = new queue<string>();
   queue<int> * length_box = new queue<int>();	
   queue<string> * user_box2 = new queue<string>();
   queue<string> * group_box2 = new queue<string>();
   queue<string> * fileSize_box2 = new queue<string>();
   queue<string> *  time_box2  = new queue<string>();
           SubFolder   = new queue<int>();
//   determineMaximum();
//   printf("%d\n",max2);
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
		return 1;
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
					       // Explicitly set valid flag (or 0)
						int ret = statx(fd, fileNameString, atflag, STATX_ALL, &statbuf);	
						if (ret == -1) {
    						cerr << "statx failed on " << fileNameString 
         					<< ": " << strerror(errno) << std::endl;
   						 continue;
						}

						user = getpwuid(statbuf.stx_uid);
						if(user == NULL)
						{ cout << "RETURNING NULL" << endl;
						   return 1;
						}
						user_box->push(string(user->pw_name)); 	
						pid_t x = statbuf.stx_gid;
						int q = (int) x;
						searchGroup(q);
						string qs;
						for(int i = 0; i<=ll; i++)
						{
							qs+=p2[i];
						}
						group_box->push(qs);
						struct timespec ts;
        				        atime2 = statbuf.stx_atime;
						const char * field;
						permissions(fileNameString,&a,optarg, permission_box);
						char tmp[256];
						snprintf(tmp, sizeof(tmp), "%llu", (unsigned long long) statbuf.stx_size);
						fileSize_box->push(tmp);				
				         	print_time(field,&atime2,time_box);
						name_box->push(fileNameString);		
					}
					
					int maximum_user = 0;
					int maximum_group = 0;
					int maximum_fileSize = 0;
					int maximum_timeSize = 0;
					while(!user_box->empty())
					{
						if( maximum_user < user_box->front().length())
							maximum_user =  user_box->front().length();
						if( maximum_group <  group_box->front().length())
							maximum_group =  group_box->front().length();
						if( maximum_fileSize < fileSize_box->front().length())
							maximum_fileSize = fileSize_box->front().length();
						if( maximum_timeSize < time_box->front().length())
							maximum_timeSize = time_box->front().length();
						user_box2->push(user_box->front());
						user_box->pop();
						group_box2->push(group_box->front());
						group_box->pop();
						fileSize_box2->push(fileSize_box->front());
						fileSize_box->pop();
						time_box2->push(time_box->front());
						time_box->pop();
					}
					
					while(!permission_box->empty())
					{	
						int offset1 = maximum_user   -  user_box2->front().length();
						int offset2 = maximum_group  -  group_box2->front().length();
						int offset3 = maximum_fileSize - fileSize_box2->front().length();
						int offset4 = maximum_timeSize - time_box2->front().length();
						
						for(int i = 0; i<offset1; i++)
						{
							user_box2->front()+=" ";
						}
						for(int i = 0; i<offset2; i++)
						{
							group_box2->front()+=" ";
						}
						string fileSize;
			    			for(int i = 0; i<offset3; i++)
						{
						   //	fileSize_box2->front()+=" ";
							fileSize+=" ";
						} 
						fileSize+=fileSize_box2->front();
						for(int i = 0; i<offset4; i++)
						{
							time_box2->front()+=" ";
						}
					if(! SubFolder->empty())
					{cout  << permission_box->front() << " " << setfill(' ') << setw(parameter) << SubFolder->front() << " " << user_box2->front() << " " <<  group_box2->front() << " " << fileSize
					<< " " << time_box2->front() << " " << name_box->front() << endl;	
					}
					else
					{ int x = 0;
					cout  << permission_box->front()  << " " << x << " " << user_box2->front() << " " <<  group_box2->front() << " " << fileSize
					<< " " << time_box2->front() << " " << name_box->front() << endl;
					}
					permission_box->pop();
					user_box2->pop();
					group_box2->pop();
					fileSize_box2->pop();
					time_box2->pop(),
					name_box->pop();
					if(!SubFolder->empty())
						SubFolder->pop();
					counter5=0;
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
