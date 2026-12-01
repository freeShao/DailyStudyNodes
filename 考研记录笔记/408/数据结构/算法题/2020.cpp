// 2020
// 1. 嵌套循环遍历三个集合s中的元素，分别计算d的值。初始化临时结果为tmp，当前最小值mind初始化为+∞，当满足tmp<mind时，更新mind内容为tmp。

// 2. 
int minDist (int s1[], int n1, int s2[], int n2, int s3[], int n3) {
    int tmp; // 临时记录当前计算值
    int mind = +inf; // 历史最小值

    for (int a=0; a<n1; a++) {
        for (int b=0; b<n2; b++) {
            for (int c=0; c<n3; c++) {
                tmp = abs(s1[a]-s2[b]) + abs(s2[b]-s3[c]) + abs(s3[c]-s1[a]); // 记录当前值
                if (tmp<mind) {
                    mind=tmp;
                }
            }
        }
    }

    return mind;
}

// 3. 时间复杂度O(n^3)；空间复杂度O(1)

// ===正确===
// 暴力
#include <stdlib.h>
int minDist(int s1[], int n1, int s2[], int n2, int s3[], int n3) {
    int mind = abs(s1[0]-s2[0]) + abs(s2[0]-s3[0]) + abs(s3[0]-s1[0]);
    for (int i = 0; i < n1; i++)
        for (int j = 0; j < n2; j++)
            for (int k = 0; k < n3; k++) {
                int tmp = abs(s1[i]-s2[j]) + abs(s2[j]-s3[k]) + abs(s3[k]-s1[i]);
                if (tmp < mind) mind = tmp;
            }
    return mind;
}

// 三指针
int minDist(int s1[], int n1, int s2[], int n2, int s3[], int n3) {
    int i = 0, j = 0, k = 0;
    int mind = abs(s1[0]-s2[0]) + abs(s2[0]-s3[0]) + abs(s3[0]-s1[0]);

    while (i < n1 && j < n2 && k < n3) {
        int tmp = abs(s1[i]-s2[j]) + abs(s2[j]-s3[k]) + abs(s3[k]-s1[i]);
        if (tmp < mind) mind = tmp;

        // 移动当前最小值所在数组的指针
        if (s1[i] <= s2[j] && s1[i] <= s3[k]) i++;
        else if (s2[j] <= s1[i] && s2[j] <= s3[k]) j++;
        else k++;
    }
    return mind;
}
