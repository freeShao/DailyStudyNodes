// 2016
// 1. 为保证|n1-n2|最小，|S1-S2|最大，故令A'为递增集合，有A1为前n/2个，A2为后n/2个，如果n为偶数，则均分，如果n为奇数，则A2多占一个元素。先对集合A冒泡排序，最后根据n的奇偶划分A1和A2。

// 2. 
void split_set(int a[], int n) {
    for (int j=n; j>0; j--) {
        for (int i=1; i<j; i++) {
            if (a[i-1]>a[i]) {
                int tmp = a[i];
                a[i] = a[i-1];
                a[i-1] = tmp;
            }
        }
    }
    if (n/2==0) {
        int a1[] = (int*) malloc (sizeof(int) * (n/2));
        int a2[] = (int*) malloc (sizeof(int) * (n/2));
        a1=a[0,n/2];
        a2=a[n/2+1,n-1];
    } else {
        int a1[] = (int*) malloc (sizeof(int) * (n/2));
        int a2[] = (int*) malloc (sizeof(int) * (n/2+1));
        a1=a[0,n/2-1];
        a2=a[n/2,n-1];
    }
}

// 3. 时间复杂度O(n^2)，空间复杂度O(1)