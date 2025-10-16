#include <stdio.h>
#include <stdlib.h>
//Node definition
struct node {
    int data;
    struct node* next;
};
typedef struct node Node;
//Create Node
Node *createNode(int value) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}
//Length of the list
int lengthOfList(Node* head) {
    int count = 0;
    Node* ptr = head;
    while (ptr != NULL) {
        count++;
        ptr = ptr->next;
    }
    return count;
}
//Insert At Begin
Node *insertAtBegin(Node *head, int value){
    Node *n = createNode(value);
    n->next = head;
    head = n;
    return head;
}
//Insert At End
Node *insertAtEnd(Node *head, int value) {
    Node *n = createNode(value);
    if (head == NULL) {
        head = n;
    } else {
        Node *ptr = head;
        while (ptr->next != NULL) {
            ptr = ptr->next;
        }
        ptr->next = n;
    }
    return head;
}
Node *insertAtPos(Node *head,int value,int pos){//Insert At Position
    int len = lengthOfList(head);
    int i;
    Node *ptr = head;
    if(pos>len){
        head = insertAtEnd(head,value);
    }else if(len==1||ptr==NULL){
        head = insertAtBegin(head,value);
    }else{
        Node *n=createNode(value);
        Node *ptr = head;
        for(i=1;i<pos-1;i++){
            ptr= ptr->next;
        }
        n->next = ptr->next;
        ptr->next=n;
        return head;
   }
   return head;
}
Node* deleteAtBegin(Node* head) {//Delete At Begin
    if (head != NULL) {
        Node* ptr = head;
        head = ptr->next;
        free(ptr);
    } else {
        printf("List is empty, deletion not possible.\n");
    }
    return head;
}
Node* deleteAtEnd(Node* head) {//Delete At End
    if (head == NULL) {
        printf("List is empty, deletion not possible.\n");
        return head;
    }
    if (head->next == NULL) { 
        free(head);
        return NULL;
    }
    Node* ptr = head;
    Node* prev = NULL;
    while (ptr->next != NULL) {
        prev = ptr;
        ptr = ptr->next;
    }
    prev->next = NULL;
    free(ptr);
    return head;
}
Node* deleteAtPos(Node* head, int pos) {//Delete At Position
    if (head == NULL) {
        printf("List is empty, deletion not possible.\n");
        return head;
    }
    if (pos <= 1) {
        head = deleteAtBegin(head);
        return head;
    }
    Node* ptr = head;
    Node* prev = NULL;
    int i;
    for (i = 1; i < pos && ptr != NULL; i++) {
        prev = ptr;
        ptr = ptr->next;
    }
    if (ptr == NULL) {
        printf("Invalid position!\n");
        return head;
    }
    prev->next = ptr->next;
    free(ptr);
    return head;
}
void displayList(Node *head) {//Display or Traverse
    if (head == NULL) {
        printf("List is empty\n");
    } else {
    	Node *ptr = head;
        while (ptr != NULL) {
            printf("%d -> ", ptr->data);
            ptr = ptr->next;
        }
        printf("NULL\n");
    }
}
Node* searchList(Node *head, int value) {//Search
    Node *ptr = head;
    while (ptr != NULL) {
        if (ptr->data == value) {
            return ptr;
        }
        ptr = ptr->next;
    }
    return NULL;
}
int main() {//Main function
    Node* head = NULL;
    Node* foundNode = NULL;
    int choice, value, pos;
    printf("\n--- Singly Linked List Menu ---\n");
    printf("1. Insert at Beginning\n");
    printf("2. Insert at End\n");
    printf("3. Insert at Position\n");
    printf("4. Delete at Beginning\n");
    printf("5. Delete at End\n");
    printf("6. Delete at Position\n");
    printf("7. Display the list\n");
    printf("8. Search for a value\n");
    printf("9. Exit\n");
    while (1) {
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                head = insertAtBegin(head, value);
                printf("%d inserted at begin\n",value);
                break;
            case 2:
                printf("Enter value: ");
                scanf("%d", &value);
                head = insertAtEnd(head, value);
                printf("%d inserted at end\n",value);
                break;
            case 3:
                printf("Enter value: ");
                scanf("%d", &value);
                printf("Enter position: ");
                scanf("%d", &pos);
                head = insertAtPos(head, value, pos);
                printf("%d inserted at pos %d\n",value,pos);
                break;
            case 4:
                head = deleteAtBegin(head);
                break;
            case 5:
                head = deleteAtEnd(head);
                break;
            case 6:
                printf("Enter position: ");
                scanf("%d", &pos);
                head = deleteAtPos(head, pos);
                break;
            case 7:
                printf("Current list: ");
                displayList(head);
                break;
            case 8:
                printf("Enter value to search: ");
                scanf("%d", &value);
                foundNode = searchList(head, value);
                if (foundNode != NULL) {
                    printf("Value %d found in the list.\n", value);
                } else {
                    printf("Value %d not found in the list.\n", value);
                }
                break;
            case 9:
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

