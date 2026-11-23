#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <sys/wait.h>
pid_t p[4];
void child1(char ** args){
	char *file = "child";
	execv(file, args);
}

int child2(int *pipefd){
	char random[3];
	srand(time(NULL));
	sprintf(random, "%d", rand()%11);
	printf("Child 2 generates: %s\n",random);
	close(pipefd[0]);
	write(pipefd[1],random,3);
	close(pipefd[1]);
	return 0;
}
int child3(int *pipefd){
	char random[3];
	srand(time(NULL));
	rand();
	sprintf(random, "%d", rand()%11);
	printf("Child 3 generates: %s\n",random);
	close(pipefd[0]);
	write(pipefd[1],random,3);
	close(pipefd[1]);
	return 0;
}
void child4(){
	char *file = "/usr/bin/date";
	for(int i = 0; i < 3; i++) 	waitpid(p[i],NULL,0);
	execl(file,NULL);
}
int main(int argc, char **argv){
	int pipefd[2];
	char readbuff[3]= "";
	pipe(pipefd);
	for(int i = 0; i < 4; i++){
		p[i] = fork();
		if(p[i] == 0){
			if(i == 0){
				child1(argv);
			}
			if(i == 1) {
				child2(pipefd);
				return 0;
			}
			if(i == 2){
				child3(pipefd);
				return 0;}
			if(i == 3){
				child4();
			}
		}
	}
		close(pipefd[1]);
		waitpid(p[1],NULL,0);
		read(pipefd[0],readbuff,3);
		printf("Parent reads Child 2 number: %s\n",readbuff);
		int c2num = atoi(readbuff);

		waitpid(p[2],NULL,0);
		read(pipefd[0],readbuff,3);
		printf("Parent reads Child 3 number: %s\n",readbuff);
		int c3num = atoi(readbuff);
		close(pipefd[0]);
		if(c2num > c3num){
			printf("Child 2 wins!\n");
		}else if(c2num < c3num){
			printf("Child 3 wins!\n");
		}else{
			printf("TIE!\n");
		}
	
	return 0;
}
