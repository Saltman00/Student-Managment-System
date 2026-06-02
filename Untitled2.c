#include <string.h>
#include <stdlib.h>
#include <stdio.h>
typedef struct Node{
    struct Node *next;	
	char name[50];
	char phone[50];
	char address[100];
	
}Node;
void insert(Node **head,char* name,char* phone,char* address){
	Node* newnode=(Node*)malloc(sizeof(Node));
	if (newnode==NULL){
		printf("error");
		return;
	}
	strcpy(newnode->name,name);
	strcpy(newnode->phone,phone);
	strcpy(newnode->address,address);
	newnode->next=*head;
	*head=newnode;
	
}
void edit(Node *head,char* name,char* newphone){
	Node *temp;
	temp=head;
	if(head==NULL){
		printf("list is empty");
		return;
	}
	while(temp!=NULL){
		if(strcmp(temp->name,name)==0){
			strcpy(temp->phone,newphone);
			return;
		}
		temp=temp->next;
	}
}
void access(Node *head,char* name){
	if(head==NULL){
		printf("list is empty");
		return
		
	}
}
void remove(Node **head,char* name){
	if(*head==NULL){
		printf("bruh list is empty");
		return;
	}
	if(strcmp((*head)->name,name)==0){
		Node *temp=*head;
		*head=(*head)->next;
		free(temp);
		return;
		
	}
	while(temp->next!=NULL){
		if(strcmp(temp->next->name,name)==0){
			Node *temp2=temp->next;
			temp->next=temp->next->next;
			free(temp2);
			return;
		}
		temp->next=temp->next
	}
	printf("couldnt find it");
}
void list(Node *head){
	if(head==NULL){
		printf("empty");
		return;
	}
	Node *temp=head;
	while(temp!=NULL){
		printf("%s",temp->name);
		temp=temp->next;
	}
}

int main() {
    // Baþlangýçta listemiz boþ (NULL)
    Node* list_head = NULL; 

    // Fonksiyonu çaðýrýrken listenin baþýna & koyuyoruz
    insert(&list_head, "Cristiano Ronaldo", "912345678", "Lisbon, Portugal");
    insert(&list_head, "Lionel Messi", "987654321", "Rosario, Argentina");

    return 0;
}
