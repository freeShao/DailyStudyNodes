// 2021
// 1.  遍历邻接矩阵顶点集，将各顶点的入度和出度统计入数组a[] 中，a的大小为顶点集最大值即MAXV。遍历数组a，记录度为奇数的顶点个数，再判断是否满足题意。

// 2. 
int IsExistEL(MGraph G) {
    if (G.numVertices == 2 && G.numEdges == 1) {
        return 1; // 若仅有两个结点一条边，则必定是EL路径
    }
    if (G.numVertices < 2) { 
        return 0;
    }

    a = (int *) malloc (sizeof(int) * MAXV); // 初始化度统计数组

    for (int u=0; u<G.numvertices; u++) {
        for (int v=0; v<G.numvertices; v++) {
            if (Edge[u][v] == 1) {
                a[u] += 1; // 记录出度和入度
            }
        }
    }

    int num = 0;
    for (int i=0; i<MAXV; i++) {
        if (a[i] % 2 != 0) {
            num++;
        }
    }
    if (num%2 != 0) {
        return 1;
    } else {
        return 0;
    }
}

// 3. 时间复杂度O(n^2)；空间复杂度O(N)
// 其中n代表顶点个数，N代表最大MAXV值


// ==== 解答 ===
int IsExistEL(MGraph G) {
    int num = 0;                       // 奇度顶点个数
    for (int i = 0; i < G.vexnum; i++) {
        int deg = 0;
        for (int j = 0; j < G.vexnum; j++)
            if (G.edge[i][j] != 0) deg++;   // 无向图：数一行非零元即度
        if (deg % 2 != 0) num++;
    }
    return (num == 0 || num == 2) ? 1 : 0;
}