#include <stdio.h>
#include <stdlib.h>

// node structure
typedef struct node {
    int data;
    struct node *next;
} Node;

// node creator
Node *creator(int data) {
    Node *new_Node = (Node *)malloc(sizeof(Node));
    new_Node->data = data;
    new_Node->next = NULL;
    return new_Node;
}

// node jointer
void connector(Node *Head, int nodeNo) {
    Node *temp = Head;
    for (int i = 1; i < nodeNo; i++) {
        int data;
        printf("Enter data for node %d: ", i + 1);
        scanf("%d", &data);

        Node *newNode = creator(data);
        temp->next = newNode;
        temp = newNode;
    }
    printf("All nodes have successfully connected.\n");
}

// iterator
void iterator(Node *Head) {
    Node *temp = Head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// insert function
void insert(int data, int pos, Node **Head) {
    Node *new_node = creator(data);

    if (pos == 1) {
        new_node->next = *Head;
        *Head = new_node;
    } else {
        Node *s = *Head;
        Node *f = s->next;

        for (int i = 2; i < pos; i++) {
            if (f == NULL) break;
            s = s->next;
            f = f->next;
        }

        new_node->next = f;
        s->next = new_node;
    }

    printf("After insertion:\n");
    iterator(*Head);
}

// delete function 
Node * deleteNode(int pos , Node *Head){
    if (pos == 1){
        Node * temp = Head;
        Head = Head->next;
        free(temp);
    }else{
        Node * fast = Head->next, *slow = Head;
        for(int i = 1 ; i < pos - 1; i++){
            if(!fast) break;
            fast = fast->next;
            slow = slow->next;
        }
        if (fast != NULL) {
            slow->next = fast->next;
            free(fast);
        }
    }
    printf("Deletion Successful \n");
    iterator(Head);
    return Head;
}

// main function
int main() {
    int headData, nodeCount;
    printf("Enter data for head node: ");
    scanf("%d", &headData);
    printf("Enter total number of nodes: ");
    scanf("%d", &nodeCount);

    if (nodeCount < 1) {
        printf("Invalid number of nodes.\n");
        return 0;
    }

    Node *Head = creator(headData);

    if (nodeCount > 1) {
        connector(Head, nodeCount);
    }

    printf("Linked list content:\n");
    iterator(Head);

    // 👇 Example insert: insert 999 at position 2
    int dataToInsert = 999;
    int insertPos = 2;
    insert(dataToInsert, insertPos, &Head); // pass address of Head

    //deletion
    Head = deleteNode(2,Head);
    return 0;
}
