#include"header.h"
int main()
{
	SLL *headptr=0;
	int op,c;
	while(1){
		printf("\033[32m MY dear! Enter Your choice\n");
		printf("1)add_begin 2)add_end 3)add_middle 4)print_data 5)count_node 6)save_file 7)read_file 8)reverse_print 9)print_rec 10)reverse_rec 11)delete_all 12)delete_node 13)search_node 14)sort_data 15)reverse_links 16)exit\033[0m\n");
		scanf("%d",&op);
		switch(op){
			case 1: add_begin(&headptr);break;
			case 2: add_end(&headptr);break;
			case 3: add_middle(&headptr);break;
			case 4: print_node(headptr);break;
			case 5: c=count_node(headptr);
				printf("Total count:%d\n",c);break;
			case 6: save_file(headptr);break;
			case 7: read_file(&headptr);break;
			case 8: reverse_print(headptr);break;
			case 9:  print_rec(headptr);break;
			case 10: reverse_rec(headptr);break;
			case 11: delete_all(&headptr);break;
			case 12: delete_node(&headptr);break;
			case 13: search_node(headptr);break;
			case 14: sort_data(headptr);break;
			case 15: reverse_links(&headptr);break;
			case 16: exit(0);
			default: printf("\033[31;1;4;5m My dear ! Unknown choice\033[0m\n");
		}
	}
}

void delete_node(SLL**ptr)
{
	if(*ptr==0)
	{
		printf("No records found\n");
		return ;
	}

	int num;
	printf("enter num to delete\n");
	scanf("%d",&num);
	SLL *del=*ptr,*prev; // started from first node
	while(del){
		if(del->rollno == num){ //if rollno found 
			if(del ==*ptr) // if it is first node 
				*ptr=del->next; // update headptr
			else // if middle /last node 
				prev->next=del->next; // update deleting node prev addr

			free(del); //delete a node 
			return;
		}
		prev=del; //follow del one step back
		del=del->next; //visit next node 
	}
	printf("Rollno not present \n");



}

void reverse_links(SLL ** ptr){
	if(*ptr==0){
		printf("No records found\n");
		return ;
	}
	int c=count_node(*ptr); // finding node count
	if(c>1){
		SLL **arr=malloc(sizeof(SLL*)*c); // created buffer
		SLL *t=*ptr; // started from first node

		int i=0;
		//////// storing all the node addr in an array
		while(t){
			arr[i]=t;
			t=t->next;
			i++;
		}
		//////////////// modify the link now
		for(i=c-1;i>0;i--)
			arr[i]->next=arr[i-1];

		arr[0]->next=0; // update first node next addr
		*ptr=arr[c-1];//update headpointer
	}



}
void add_middle(SLL **ptr)
{
	SLL *new,*last;
	new=malloc(sizeof(SLL)); //create a node
	printf("enter rollno name and marks\n");
	scanf("%d%s%f",&new->rollno,new->name,&new->marks);

	// if no records found / new rollno < first rollno 
	if((*ptr==0) || (new->rollno < (*ptr)->rollno)){
		new->next=*ptr;  // update new next addr
		*ptr=new; // update headpointer

	}
	else
	{
		last=*ptr;  // update a last position/ middle position
		while((last->next!=0) && (new->rollno > last->next->rollno))
			last=last->next; // visit next node 

		new->next=last->next; // update new  node 
		last->next=new;  // update previous node 


	}


}

void sort_data(SLL *ptr)
{
	if(ptr==0){
		printf("No records found\n");
		return ;
	}

	int i,j,c=count_node(ptr); // finding node count
	SLL *p1=ptr,*p2,t ;
	for(i=0;i<c-1;i++)
	{
		p2=p1->next; //always starts from p1 next
		for(j=0;j<c-1-i;j++){ ///// swapping the content
			if(p1->rollno > p2->rollno){
				t.rollno=p1->rollno;
				strcpy(t.name,p1->name);
				t.marks=p1->marks;

				p1->rollno=p2->rollno;
				strcpy(p1->name,p2->name);
				p1->marks=p2->marks;

				p2->rollno=t.rollno;
				strcpy(p2->name,t.name);
				p2->marks=t.marks;
			}
			p2=p2->next; // visit next node 
		}
		p1=p1->next; // shift to next node  
	}


}


void search_node(SLL *ptr)
{
	if(ptr==0){
		printf("No records found\n");
		return ;
	}
	char name[20];
	printf("enter name to search\n");
	scanf("%s",name);
	int f=0;
	while(ptr){
		if(strcmp(ptr->name,name)==0){ //searching in data base
			printf("%d %s %f\n",ptr->rollno,ptr->name,ptr->marks);  
			f=1;
		}   
		ptr=ptr->next; // visit next node
	}
	if(f==0)
		printf("Name not found\n");

}

void print_rec(SLL *ptr)
{
	if(ptr){
		printf("%d %s %f\n",ptr->rollno ,ptr->name,ptr->marks);
		if(ptr->next!=0)
			print_rec(ptr->next);
	}
	else
		printf("No records found\n");
}

void reverse_rec(SLL *ptr)
{
	if(ptr){
		if(ptr->next!=0)
			reverse_rec(ptr->next);
		printf("%d %s %f\n",ptr->rollno ,ptr->name,ptr->marks);
	}
	else
		printf("No records found\n");
}

void delete_all(SLL **ptr)
{
	if(*ptr==0){
		printf("No records found\n");
		return;
	}
	int c=1;
	SLL *del=*ptr; //always starts from first
	while(del){
		*ptr=del->next;
		free(del);
		printf("Node deleted :%d\n",c++);
		sleep(1);
		del=*ptr;
	}
	printf("all the nodes deleted\n");


}
void reverse_print(SLL *ptr){
	if(ptr==0){
		printf("No records found\n");
		return;
	}
	SLL *t;
	int i,j,c=count_node(ptr); // finding node count
	for(i=0;i<c;i++)
	{
		t=ptr;//always starts from first node 
		for(j=0;j<c-1-i;j++)
			t=t->next;

		printf("%d %s %f\n",t->rollno,t->name,t->marks);
	}

}


void read_file(SLL**ptr)
{
	SLL *new,*last;
	FILE *fp;
	fp=fopen("std.txt","r");
	if(fp==0){
		printf("No file found\n");
		return;
	}
	while(1){
		new=malloc(sizeof(SLL)); //create a node
		if(fscanf(fp,"%d%s%f",&new->rollno,new->name,&new->marks)==-1)
			break;

		new->next=0; // update new next addr always zero 
		if(*ptr==0) // if no records present then
			*ptr=new; // update headpointer
		else{ // otherwise 
			last=*ptr; // starts from first node
			while(last->next) // find the last node 
				last=last->next;

			last->next=new;    // update last node next addr
		}
	}
}


void add_end(SLL**ptr)
{
	SLL *new,*last;
	new=malloc(sizeof(SLL)); //create a node
	printf("enter rollno name and marks\n"); //scan the data 
	scanf("%d%s%f",&new->rollno,new->name,&new->marks);

	new->next=0; // update new next addr always zero 
	if(*ptr==0) // if no records present then
		*ptr=new; // update headpointer
	else{ // otherwise 
		last=*ptr; // starts from first node
		while(last->next) // find the last node 
			last=last->next;

		last->next=new;    // update last node next addr
	}
}



/////////////// create  a node always at first
void add_begin(SLL **ptr)
{
	SLL *new; 
	new=malloc(sizeof(SLL)); //create a node 
	printf("enter rollno name and marks\n"); //scan the data 
	scanf("%d%s%f",&new->rollno,new->name,&new->marks);
	new->next=*ptr;     //update newly created node next addr
	*ptr=new; // update headptr
}

void print_node(SLL *ptr)
{
	if(ptr==0){
		printf("No records found\n");
		return ;
	}
	while(ptr){ //till last travel
		printf("%d %s %f\n",ptr->rollno,ptr->name,ptr->marks);//prnting
		ptr=ptr->next; //visit next node 
	}
}
/////////count all the nodes in SLL
int count_node(SLL *ptr)
{
	int c=0;
	while(ptr){ // till last
		c++; // increment count
		ptr=ptr->next; // visit next node 
	}
	return c; // finally return count
}

void save_file(SLL *ptr)
{
	if(ptr==0){
		printf("No records found\n");
		return ;
	}
	FILE *fp;
	fp=fopen("std.txt","w");
	while(ptr){ //travel till last 
		fprintf(fp,"%d %s %f\n",ptr->rollno,ptr->name,ptr->marks);//storing in file
		ptr=ptr->next; //visit next node 
	}
	fclose(fp);

}

