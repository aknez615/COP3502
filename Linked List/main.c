#include<stdio.h>
#include<stdlib.h>
#include "main.h"

//this function takes an item and insert it in the linked list pointed by root.
node*  insert_front(node *root, int item)
{
	node *temp;
	//create a new node and fill-up the node
	temp= (node *) malloc(sizeof(node));
	temp->data=item;
	temp->next=NULL;
	if(root==NULL) //if there is no node in the linked list
        root=temp;
    else //there is an existing linked list, so put existing root after temp
    {
        temp->next = root; //put the existing root after temp
        root = temp; //make the temp as the root!
    }
  return root;

}

node* reverse(node* head) {
    node *main_list;
    node *reversed_list;

    main_list = head;
    reversed_list = NULL;

    while (main_list != NULL) {
        node *temp;
        temp = main_list;
        main_list = main_list->next;
        temp->next = reversed_list;
        reversed_list = temp;
    }
    return reversed_list;
}

void insertToPlace(node* head, int val, int place) {
        if (head == NULL || place <= 1) {
        printf("\nList is empty or place is not valid");
        return;
    }

    node *temp;
    node *current;
    int count = 1;

    temp = malloc(sizeof(node));
    temp->data = val;
    temp->next = NULL;

    current = head;

    while (count < place - 1 && current->next != NULL) {
        current = current->next;
        count++;
    }

    temp->next = current->next;
    current->next = temp;
}

void display(node* t)
{
  printf("\nPrinting your linked list.......");

	while(t!=NULL)
	{
		printf("%d ",t->data);
		t=t->next;
	}

}
int main()
{
	node *root=NULL; //very important line. Otherwise all function will fail
	int ch, ele, v, place;
	while(1)
	{
		printf("\nMenu: 1. insert at front, 2. reverse list 3. insert to place 0. exit: ");
	    scanf("%d",&ch);
		if(ch==0)
		{
			printf("\nGOOD BYE>>>>\n");
			break;
		}
		if(ch==1)
		{
			printf("\nEnter data (an integer): ");
			scanf("%d",&ele);
			root = insert_front(root, ele);

      display(root);

		}
		if(ch==2)
		{
            root = reverse(root);
			printf("\nList reversed.");
      display(root);

		}
	  if(ch==3)
	  {
		  printf("\nEnter data (an integer) and place (>1) separated by space: ");
		  scanf("%d %d",&v, &place);
		  insertToPlace(root, v, place);
      display(root);

		}
	}
  return 0;
}
