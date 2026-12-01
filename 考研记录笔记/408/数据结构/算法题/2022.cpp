// 2022
// 1. 二叉搜索树需要满足左孩子小于根结点小于右孩子。因此在数组中表示为当前结点i，则其左孩子对应数组中为SqBiTnode[2i+1]，右孩子为SqBiTnode[2i+2]。遍历数组元素，当不满足上述二叉搜索树条件时，则直接返回false。

// 2. 
bool is_scanTree (SqBiTree T, int ElemNum) {
    for (int i=0; i<ElemNum; i++) {
        if (T[2*i+1] > T[i] || T[i] > T[2*i+2]) {
            return false; // 当左孩子大于根，或根大于右孩子时，不满足
        }
    }
    return true; // 全部结点均满足时，为二叉搜索树
}



// ======= 解答 =======
bool InOrderCheck(SqBiTree T, int i, int ElemNum, int &pre, bool &first) {
    if (i >= ElemNum || T[i] == -1) return true;   // 越界或空结点，视为合法

    if (!InOrderCheck(T, 2*i+1, ElemNum, pre, first)) return false;  // 左

    if (!first && T[i] <= pre) return false;       // 中序位置：必须严格递增
    first = false;
    pre = T[i];

    return InOrderCheck(T, 2*i+2, ElemNum, pre, first);  // 右
}

bool is_scanTree(SqBiTree T, int ElemNum) {
    int pre = 0;
    bool first = true;
    return InOrderCheck(T, 0, ElemNum, pre, first);
}