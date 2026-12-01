/*
// 初始化一个数组s，其下标对应为链表值的绝对值，其中内容初始化为0，遍历链表，对每个结点对应值对应数组下标的内容+1。
// 同时比对当前下标，若是0，则内容记为1；若非0，则跳过当前结点，指针后移。

typedef int ElemType;
typedef struct LNode{
    ElemType data; // 数据域
    struct LNode *next; //指针域
} LNode, *LinkList;

void RemoveSame (LinkLIst &L, int n) {
    s = (int*) malloc(n * sizeof(int)); //初始化大小为n的数组s
    for (int i =0;i<n;i++){
        s[i]=0; // 初始化均为0
    }

    // 若L初始为空，或仅有一个结点时，不必删除
    if (L == NULL || L->next==NULL || L->next->next==NULL){return;} 
    LNode *p = L->next; //记录首个结点
    LNode *temp; // 临时结点

    s[abs(p->data) - 1]; //首个元素记录为1
    while (p->next != NULL) {
        if (s[abs(p->data) - 1] == 0){// 当前元素未被记录
            s[abs(p->data) - 1] == 1; //记录为1
            temp->next = p; //记录下一个指针
            p = p->next; //指针后移    
        } else{
            temp = p; // 记录当前临时结点
        }
    }
}

// 时间复杂度O(m)，m是元素个数
// 空间复杂度O(n)，n是绝对值最大值
*/

void RemoveSame(LinkList L, int n) {
    if (L == NULL || L->next == NULL) return;

    int *s = (int*)malloc((n + 1) * sizeof(int));
    for (int i = 0; i <= n; i++) s[i] = 0;

    LNode *pre = L, *p = L->next;
    while (p != NULL) {
        int idx = abs(p->data);        // 用 1..n 作下标，避免 -1 混淆
        if (s[idx] == 0) {             // 第一次出现，保留
            s[idx] = 1;
            pre = p;
            p = p->next;
        } else {                       // 重复，删除
            pre->next = p->next;
            free(p);
            p = pre->next;
        }
    }
    free(s);
}


// 2015
// 1. 定义两个快慢指针，慢指针初始指向首个结点，快指针初始指向首个的下一个结点。比较两指针的data域内容的绝对值大小，若相同，则快指针后移，慢不动，重复比较，当快指针指向空时，再令慢的next指针指向NULL；若是不同，则慢next指向快指针所指后，两个指针一起后移，重复上述步骤。

// 2. 
typedef struct LNode {
    int data; // 数据域
    struct LNode * link; // 指针域
}LNode *, LinkList;

// 3. 
void remove_same(LinkList &L) {
    if (L==NULL || L->link==NULL || L->link->link == NULL) {return;} // 若无结点或仅有一个结点时无需操作

    LNode * slow = L->link; // 初始化快慢指针
    LNode * fast = L->link->link;

    while (fast != NULL) {
        if (abs(fast->data) == abs(slow->data)) { // 若二者数值域绝对值相同，快指针后移
            fast = fast->link;
        } else { // 否则令slow下一指向fast，再二者同时后移
            slow->next = fast;
            slow=slow->next;
            fast = fast->next;
        }
    }
    slow->next = NULL; // slow最后指向空
    return;
}

// 4. 时间复杂度O(n)；空间复杂度O(1)