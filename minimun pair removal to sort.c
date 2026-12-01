#include <stdlib.h>

struct Node {
int data;
struct Node *prev, *next;
};

int minimumPairRemoval(int* nums, int numsSize) {
struct Node *head = NULL, *tail = NULL, *temp, *node;
int i, count = 0;

for (i = 0; i < numsSize; i++) {
node = (struct Node*)malloc(sizeof(struct Node));
node->data = nums[i];
node->prev = tail;
node->next = NULL;

if (head == NULL)
head = node;
else
tail->next = node;

tail = node;
}

while (1) {
int sorted = 1;

temp = head;

while (temp != NULL && temp->next != NULL) {
if (temp->data > temp->next->data) {
sorted = 0;
break;
}
temp = temp->next;
}

if (sorted)
break;

int minSum = 2147483647;
struct Node *minNode = NULL;

temp = head;

while (temp != NULL && temp->next != NULL) {
int sum = temp->data + temp->next->data;

if (sum < minSum) {
minSum = sum;
minNode = temp;
}

temp = temp->next;
}

node = minNode->next;
minNode->data += node->data;

minNode->next = node->next;

if (node->next != NULL)
node->next->prev = minNode;
else
tail = minNode;

free(node);
count++;
}

temp = head;
while (temp != NULL) {
node = temp;
temp = temp->next;
free(node);
}

return count;
}
