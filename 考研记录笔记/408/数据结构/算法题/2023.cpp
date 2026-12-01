// 2023
// 1. 定义一个数组res[]，记录图中顶点度情况，出度则加1，入度则减1。随后初始化knum记录满足条件的k顶点数目，遍历顶点集，若对应度数组值大于零，则将顶点输出，并且knum+1，最后返回knum值。

// 2. 
int printVertices(MGraph G) {
    if (G.numVertices == 0) {return 0;} // 若无顶点，则必定无k顶点

    res = (int *) malloc (sizeof(int) * G.numVertices); // 初始化记录数组
    // 此处错误，改为：int *res=(int *) malloc (sizeof(int) * G.numVertices);

    for (int i=0; i<G.numVertices; i++) {
        res[i] =0; // 初始化为0
    }

    for (int u=0; u<G.numVertices; u++) {
        for (int v=0; v<G.numVertices; v++) {
            if (Edge[u][v] == 1) { // 出度统计
                res[u]++;
            }
        }
    }

    for (int u=0; u<G.numVertices; u++) {
        for (int v=0; v<G.numVertices; v++) {
            if (Edge[v][u] == 1) { // 入度统计
                res[u]--; 
            }
        }
    }
    int knum = 0; // 初始化 k顶点记录
    for (int i=0; i<G.numVertices; i++) {
        if (res[i] > 0) { // 满足k顶点定义时
            printf("%c", VerticesList[i]); // 输出顶点
            knum++; // 计数增加
        }
    }
    return knum;
}
