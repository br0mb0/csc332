#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

void flag(int f){
	printf("Flag %d",f);
	return;
}
struct node
{
	int data;
	struct node *next;
	struct node *prev;
};

struct node *head;

void insertAtBeginning(int data){
	struct node *newNode;
	newNode = malloc(sizeof(struct node));
	newNode->data = data;
	newNode->next = head;
	newNode->prev = NULL;
	if (head != NULL) head->prev = newNode;
	head = newNode;
	return;
}

void insertAtEnd(int data){
	if(head == NULL){
		insertAtBeginning(data);
		return;
	}
	struct node *newNode;
	newNode = malloc(sizeof(struct node));
	newNode->data = data;
	newNode->next = NULL;

	struct node *temp = head;
	while(temp->next != NULL){
		temp = temp->next;
	}
	temp ->next = newNode;
	newNode->prev = temp;
	return;
}

void insertAfter(int data, int previous){
	struct node *newNode;
	newNode = malloc(sizeof(struct node));
	newNode->data = data;

	struct node *currentNode = head;
	while(currentNode != NULL && currentNode->data != previous){
		currentNode = currentNode->next;
	}
	
	if(currentNode != NULL){
		newNode->next = currentNode->next;
		newNode->prev = currentNode;
		currentNode->next = newNode;
		newNode->next->prev = newNode;
	}
	return;
}
void deleteAtHead(){
	struct node *temp;
	temp = head;
	head = head->next;
	if(head != NULL) head->prev = NULL;
	free(temp);
	return;
}
void deleteByValue(int data){
	if(head == NULL) return;
	struct node *currentNode = head;
	if(currentNode->data == data){ 
		deleteAtHead();
		return;
	}
	while(currentNode != NULL){
		if(currentNode->data == data){
			if(currentNode->prev !=NULL) currentNode->prev->next = currentNode->next;
			if(currentNode->next !=NULL) currentNode->next->prev = currentNode->prev;
			free(currentNode);
			break;
		}
		currentNode = currentNode->next;
	}
	return;
}
void printlist(){
	struct node *temp = head;

	while(temp != NULL){
		printf("%d ",temp->data);
		temp = temp->next;
	}
	printf("\n\n");
	return;
}

int main(int argc, char **argv){
	int fd;
	char f[2]="";
	char buff[256] = "";
	char choice = '1';
	int input;
	int input2;
	//Initializing Linked List
	fd = open(argv[1],O_RDONLY);
	if (fd < 0){
		perror("Can't Open Linked List File");
		exit(1);
	}
	while(read(fd,f,1)){
		if(f[0] == ' '|| f[0] == '\n'){
			insertAtEnd(atoi(buff));
			strcpy(buff,"");
		}else{
		strcat(buff,f);
		}
	}

	//main loop
				printlist();
	while(choice != '0'){
		printf("What do you want to do?\n To insert a new node, press 1\n To insert a new node after a given node, press 2\n To delete a node press 3\n To exit, press 0\n Your choice: ");

		scanf(" %c",&choice);
		printf("\n");
		switch (choice)
		{
			case '1': 
				printf("Insert your node number: ");
				scanf("%d",&input);
				printf("\n");

				insertAtEnd(input);
				printlist();
				break;
			case '2':
				printf("Insert your node number: ");
				scanf("%d",&input);
				printf("\n");

				printf("Insert previous node number: ");
				scanf("%d",&input2);
				printf("\n");

				insertAfter(input,input2);
				printlist();
				break;
			case '3':
				printf("Insert the node number you want to delete: ");
				scanf("%d",&input);
				printf("\n");

				deleteByValue(input);
				printlist();
				break;
			case '0':
				break;
			default: printf("Invalid Choice\n\n");
				break;
		}
	}
	//print list at the end
	if (head == NULL) return 0;
	struct node *temp = head;

	while(temp->next != NULL){
		printf("%d ",temp->data);
		temp = temp->next;
	}
	printf("%d ",temp->data);
	printf("\n\n");

	while(temp != NULL){
		printf("%d ",temp->data);
		temp = temp->prev;
	}
	printf("\n\n");



	return 0;	
}
