#include <stdio.h>
#include <fcntl.h>
#include <sys/dir.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

void flag(int flagc){
	printf("flag %d\n",flagc);
}
int is_exl(char *ext, char *path){
	int fd;
	char *f=(char*)calloc(1,sizeof(char));
	char buff[256] = "";
	fd = open(path,O_RDONLY);
	if (fd < 0) {
		perror("Can't Open Exclusion File");
		exit(1);
	}
	while(read(fd,f,1)){
		if(*f == ' '|| *f == '\n'){
			if(!strcmp(ext,buff)) return 1;
			strcpy(buff,"");
		} else{
		strcat(buff,f);
		}
	}
	return 0;
}

int get_ext(char *fname, char*fbuff){
	if(strrchr(fname,'.')==NULL) return 1;
	strcpy(fbuff,strrchr(fname,'.'));
	return 0;
}
int main(int argc, char **argv){
	int donefd = atoi(argv[argc-1]);
	struct stat statbuf;
	char cwd[256];
	getcwd(cwd,sizeof(cwd));
	char dirpath[256]; 
	char expath[256];
	if (argc < 4){
		printf("Child 1: not enough args\n");
		write(donefd,"x",1);
		close(donefd);
		return 0;
	}
	if (argv[1][0] == '/'){
		strcpy(dirpath,argv[1]);	
	} else {
		strcpy(dirpath,strcat(cwd,"/"));
		strcat(dirpath,argv[1]);
	}

	if (argv[2][0] == '/'){
		strcpy(expath,argv[2]);	
	} else {
		strcpy(expath,cwd);
		strcat(expath,argv[2]);
	}
		
	DIR *dir = opendir(dirpath);
	if(dir == NULL){
		perror("Can't Open Directory");
		write(donefd,"x",1);
		close(donefd);
		exit(1);
	}
	struct dirent *dp;

	char dentry[256];
	char fext[256];
	char dbuff[256];
	char dirlist[20][256];
	int dirlistsz = 0;
	strcat(dirpath,"/");
	for (dp = readdir(dir); dp != NULL; dp = readdir(dir))
	{
		strcpy(dentry,dirpath);
		strcat(dentry,dp->d_name);
		
		stat(dentry, &statbuf);
		
		
		if(!S_ISDIR(statbuf.st_mode)){
			if(!get_ext(dp->d_name,fext) && !is_exl(fext,expath)){
				strcpy(dbuff,dirpath);
				strcat(dbuff,&fext[1]);
				if(!mkdir(dbuff,0755)){
					strcpy(dirlist[dirlistsz],dbuff);
					dirlistsz++;
				}
				strcat(dbuff,"/");
				strcat(dbuff,dp->d_name);
				rename(dentry,dbuff);
			}
		}

	}
	closedir(dir);
	int sum;
	for (int i = 0; i < dirlistsz; i++){
		dir = opendir(dirlist[i]);
		if(dir == NULL){
				perror("Can't Open Directory");
				write(donefd,"x",1);
				close(donefd);
					exit(1);
		}
		sum = 0;

		for (dp = readdir(dir); dp != NULL; dp = readdir(dir)){
			strcpy(dentry,dirlist[i]);
			strcat(dentry,"/");
			strcat(dentry,dp->d_name);
			
			stat(dentry, &statbuf);
			if(!S_ISDIR(statbuf.st_mode)){
				sum += statbuf.st_size;
			}
		}
	//	printf("Folder: %s Size: %ld bytes\n",strrchr(dirlist[i],'/'),sum);
	}
	write(donefd,"x",1);
	close(donefd);
	return 0;	
}
