// 2018
// // 1. 申请一个长度为当前数组最大正整数的数组空间res。遍历原数组a，以找到该值。之后依次遍历数组a，对应元素>0时，对应res[i]值+1。最后遍历res，输出首个res[i]==0的下标i，即为所求，若无，最后return即可。

// // 2. 代码
// int find_min(int a[], int n) { 
//     int tmp = 0;
//     for (int i==; i<n; i++) { // 找出最大正整数
//         if (a[i] > tmp) { 
//             tmp = a[i];
//         }
//     }

//     res[] = (int *) malloc (sizeof(int) * tmp); // 申请足够空间
//     for (int i=0; i<tmp; i++) { // 空间初始化全0
//         res[i] = 0;
//     }

//     for (int i=0; i<n; i++) {
//         if (a[i] > 0) { // 对应是正整数时，对应下标位置自增
//             res[a[i]]++;
//         }
//     }
//     for (int i=1; i<tmp; i++) { // 找到首个值为0的res，输出下标
//         if (res[i] == 0) {return i;}
//     }
//     return 0; //否则返回0，表示不存在
// }

// // 3. 时间复杂度：O(n)；空间复杂度：O(N)。其中N代表最大正整数的值


int find_min(int a[], int n) {
    int tmp = 0;
    for (int i = 0; i < n; i++)
        if (a[i] > tmp) tmp = a[i];

    if (tmp == 0) return 1;              // 全非正整数，答案是 1

    int *res = (int *)malloc(sizeof(int) * (tmp + 2));
    for (int i = 0; i <= tmp + 1; i++) res[i] = 0;

    for (int i = 0; i < n; i++)
        if (a[i] > 0) res[a[i]] = 1;     // 标记出现过

    int ans = 1;
    for (int i = 1; i <= tmp + 1; i++) {
        if (res[i] == 0) { ans = i; break; }
    }
    free(res);
    return ans;
}