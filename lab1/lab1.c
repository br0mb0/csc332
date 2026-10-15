#include <stdio.h>
#include <fcntl.h>
#include <sys/dir.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <string.h>
#include <unistd.h>

int is_exl(char *ext, char *path){
	int fd;
	char f;
	fd = open(ext,O_RDONLY);
	if (fd < 0) {
		perror("r1");
		exit(1);
	}
	while(

}

int get_ext(char *fname, char*fbuff){
	char f[256];
	for(int i = strlen(fname); i > -1; i--){
		if(fname[i] == '.'){
			for(int j = i+1; j < strlen(fname); j++){
				f[j-i-1]=fname[j];
			}
			strcpy(fbuff,f);
			return 0;
		}
	}
	return 1;
}
int main(int argc, char **argv){

	
	struct stat statbuf;
	char cwd[256];
	getcwd(cwd,sizeof(cwd));
	char dirpath[256]; 
	char expath[256];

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
		strcat(dirpath,argv[2]);
	}
		
	DIR *dir = opendir(dirpath);
	struct dirent *dp;

	char dentry[256];
	char fext[256];
	char dbuff[256];
	for (dp = readdir(dir); dp != NULL; dp = readdir(dir))
	{

		strcpy(dentry,strcat(dirpath,"/"));
		strcat(dentry,dp->d_name);
		
		stat(dentry, &statbuf);



		if(!S_ISDIR(statbuf.st_mode)){
			get_ext(dp->d_name,fext);

			strcpy(dbuff,dirpath);
			strcat(dbuff,fext);

			mkdir(dbuff,0755);
			strcat(dbuff,"/");
			strcat(dbuff,dp->d_name);
			rename(dentry,dbuff);
		}
	//	if(mkdir(

	}
	
}
