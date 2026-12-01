// 2019
// 1. 首先定义从开始处的快慢指针fast和slow，遍历链表L，fast每次走两步，slow每次走一步，当fast的下一个位置为空时，此时slow处于链表中点。
// 从中点将原L拆分成L1和L2两个链表，对L2进行逆置，最后再遍历L1，将L2‘间隔插入。

// 2. 
void newL(LinkList &L) {
    if (L==NULL || L->next==NULL || L->next->next==NULL) { return;}

    // 定义快慢指针
    NODE * fast = L->next;
    NODE * slow = L->next;
    while (fast->next != NULL) {          // ❌ fast->next 非空不代表 fast->next->next 安全
        slow = slow->next;
        fast = fast->next->next;          // ❌ 当 fast->next->next 为 NULL 时，下一轮 fast->next 解引用崩溃
    }
    // ✅ 改为：while (fast != NULL && fast->next != NULL) { slow = slow->next; fast = fast->next->next; }
    // ✅ 循环结束后 slow 指向前半最后一个结点（或中点），需断开：slow->next = NULL;（见下）

    // 定义新的头结点指向后半链表起始
    NODE * L2;
    L2->next = slow;                      // ❌ L2 是野指针，未分配内存，解引用崩溃
    // ✅ 改为：NODE *L2 = (NODE *)malloc(sizeof(NODE)); L2->next = slow;
    // ✅ 但更常见：先保存后半起点 NODE *back = slow->next; slow->next = NULL; 不用额外头结点

    // 对L2逆置
    NODE * prev = NULL;
    NODE * p = L2->next;                  // ❌ 若 L2 未分配，这里也崩；且 p 与后面合并段的 p 重复定义
    while (p!=NULL) {
        NODE * q = p->next;
        p->next = prev;
        prev=p;
        p=q;
    }
    free(p); free(q); free(prev);         // ❌ 致命：p 是 NULL，q 是临时变量，prev 是逆置后 L2 的新首结点！
                                          // ❌ free(prev) 把整个后半链表头释放，后续合并访问已释放内存 → 崩溃
    // ✅ 逆置题不 free 任何结点：逆置只是改 next，结点要保留。删掉这一整行 free。

    NODE * p = L->next;                   // ❌ 同一作用域重复定义 p（上面已定义 NODE *p）
    NODE * q = L2->next;                  // ❌ L2 若未分配/未正确指向逆置后的头，q 错
    // ✅ 逆置后 L2 的新头是 prev，应：NODE *q = prev;（或 L2->next = prev; q = L2->next;）
    // ✅ 合并段指针改名，如 NODE *p1 = L->next, *q1 = ...;

    while (p!=NULL) {                     // ❌ 应以 q 不为空为条件（后半可能先走完），且 p 可能先到 NULL
        NODE * tmp1 = p->next;
        NODE * tmp2 = q->next;
        p->next = q;
        q=tmp2;                           // ❌ 缺 q->next = tmp1; 只写了 p->next=q，q 后面的链被丢掉
        p=tmp1;                           // ❌ 指针推进不完整，合并结果断裂
    }
    // ✅ 正确间隔插入：
    // while (q != NULL) {
    //     NODE *pnext = p->next;
    //     NODE *qnext = q->next;
    //     p->next = q;
    //     q->next = pnext;      // ← 缺这一步
    //     p = pnext;
    //     q = qnext;
    // }
}

// 3. 时间复杂度O(n)；空间复杂度O(1)


void newL(LinkList L) {
    if (!L || !L->next || !L->next->next) return;

    // 1. 快慢指针找中点
    LNode *slow = L->next, *fast = L->next;
    while (fast->next && fast->next->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    // slow 指向中点（前半最后一个结点）
    LNode *L2 = slow->next;   // 后半起点
    slow->next = NULL;        // 断开前半

    // 2. 逆置后半 L2
    LNode *prev = NULL, *p = L2;
    while (p) {
        LNode *q = p->next;
        p->next = prev;
        prev = p;
        p = q;
    }
    L2 = prev;                // 逆置后的后半头

    // 3. 间隔合并
    LNode *p1 = L->next, *q1 = L2;
    while (q1) {
        LNode *pnext = p1->next;
        LNode *qnext = q1->next;
        p1->next = q1;
        q1->next = pnext;
        p1 = pnext;
        q1 = qnext;
    }
}


semaphore bowl = m; // m个碗
for (int i=0; i<n; i++) {
    semaphore chop[i] = 1; // 第i个筷子
}
semaphore usechop = 1; // 互斥取筷子

哲学家 i {
    while (1) {
        思考;
        P(bowl); // 申请碗
        P(usechop); // 互斥取筷子

        if (chop[i] == 1 && chop[(i+1)%i] == 1) {
            P(chop[i]);
            P(chop[(i+1)%i]);
            V(usechop);
            进食;
            V(chop[i]);
            V(chop[(i+1)%i]);
            V(bowl);
        } else {
            V(usechop); // 释放筷子锁
            V(bowl); // 释放碗
        }
        思考;
    }
}