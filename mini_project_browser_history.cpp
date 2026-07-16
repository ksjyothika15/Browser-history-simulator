#include<stdio.h>
#include<stdlib.h>
#include<string.h>
struct develop{
	char page[100];
	struct develop *next, *prev;
};
struct develop *current=NULL;
struct develop *first=NULL;
void visit(char page[]);
void backward();
void forward();
void display_currpage();
void display_history();
void deleteforwardtabs();

void visit(char page[]){
   struct develop *newnode = (struct develop*)malloc(sizeof(struct develop));
    strcpy(newnode->page,page);
    newnode->next = NULL;
    if(first == NULL){
    	newnode->prev = NULL;
    	first = newnode;
		current = newnode;
	}
	else{
		if(current->next!=NULL){
		deleteforwardtabs();
	}
		current->next=newnode;
		newnode->prev = current;
		current = newnode;
	}
}

void deleteforwardtabs(){
	struct develop *temp;
	temp = current->next;
	while(temp!=NULL){
		struct develop *t = temp->next;
		free(temp);
		temp = t;
	}
	current->next=NULL;
}
void backward(){
    if(current == NULL) printf("No browsing history\n");
	else if(current->prev==NULL) printf("No previous page available\n");
	else{
	    current = current->prev;
	}
}
void forward(){
	if(current == NULL) printf("No browsing history\n");
	else if(current->next==NULL) printf("No next page available\n");
	else{
		current = current->next;
	}
}
void display_currpage(){
	if(current==NULL){
		printf("There is no browsing history\n");
		return;
	}
    printf("Current page:%s\n",current->page);
}
void display_history(){
	struct develop * temp = first;
	if(first==NULL) {
	printf("There is no browsing history!!\n"); 
	return;
	}
	while(temp != NULL){
		if(temp==current){
			printf("%s--->Current page\n", temp->page);
			
		}
		else{
			printf("%s\n", temp->page);
		}
		temp = temp->next;
	}
}
int main(){
	int num;
	char page[50];
	while(1){
	
	printf("----------BROWSER HISTORY----------\nEnter 1 for visting\nEnter 2 for moving to back tab\nEnter 3 for moving to next tab\nEnter 4 for displaying the current page\nEnter 5 for displaying the history:\nEnter 6 for Exit:\n");
	scanf("%d", &num);
	switch(num){
		case 1: 
		printf("Enter page name : ");
		scanf("%s",page);
		visit(page); break;
		case 2: backward(); break;
		case 3: forward(); break;
		case 4: display_currpage(); break;
		case 5: display_history(); break;
		case 6: exit(0);
		default: printf("Enter valid number!!");
	}
}
return 0;
}
