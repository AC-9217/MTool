#include <iostream>
#include <malloc.h>
#include <cstring>

#define Version "Version:1.0\nemail:AC-9217@outlook.com\n注：作者保留所有权利，严禁商用！！！"
#define MatrixCacheSize 100
//帮助菜单
void menu1() {
    printf("in:输入矩阵\n");
    printf("out:输出矩阵\n");
    printf("mu;矩阵乘法\n");
    printf("rt:手动行变换\n");
    //printf("rrt:自动行变换\n");
    printf("先使用in功能输入矩阵，之后再调用计算功能");
}


//---------------------tools----------------------//
void printMatrix(int order);// 矩阵打印工具   输入编号，打印内容
void storageMatrix(double **m,int order);//矩阵存储
double scanfFenShu();//适配小数和分数形式的数字输入
//---------------------IO类----------------------//
void MatrixInput();//矩阵输入
void MatrixOnput();//矩阵输出
//---------------------计算类----------------------//
void MatrixMultiplication();//矩阵乘法A*B
void RowTransformation();//4 矩阵行变换


//---------------------全局变量----------------------//
double **Cache[MatrixCacheSize+1];
bool ifCache[MatrixCacheSize+1];
int MatrixSizes[MatrixCacheSize+1][2];




int main()
{
    char input[1000];
    while(true) {
        printf("\n\n请选择功能：");
        scanf("%99s",&input);
        if(strcmp(input,"help")==0) menu1();
        else if(strcmp(input,"version")==0) printf(Version);
        else if(strcmp(input,"in")==0) MatrixInput();
        else if(strcmp(input,"out")==0) MatrixOnput();

        else if(strcmp(input,"rt")==0) RowTransformation();
        else if(strcmp(input,"mu")==0) MatrixMultiplication();

        else printf("找不到对应功能，输入\"help\"获取帮助。");

    }
    return 0;
}
//---------------------tools----------------------//
// 矩阵打印工具
void printMatrix(int order) {
    printf("\n ");
    int n=MatrixSizes[order][0];
    int m=MatrixSizes[order][1];
    for(int i=0;i<m;i++) {
        printf("%6d",i);
    }
    printf("\n");
    for(int i=0;i<n;i++) {
        printf("%d: ",i);
        for(int j=0;j<m;j++) printf("%5.2lf ",Cache[order][i][j]);
        printf("\n");
    }
}
//矩阵存储
void storageMatrix(double **matrix,int order,int n,int m) {
    //如果被占用了，先初释放
    if(ifCache[order]) free(Cache[order]);
    //输入尺寸
    MatrixSizes[order][0]=n;MatrixSizes[order][1]=m;
    //输入内容
    Cache[order]=matrix;
    ifCache[order]=true;
}
//适配小数和分数形式的数字输入
double scanfFenShu() {
    //可以直接输入一个浮点数
    //也可以输入“浮点数/浮点数”的形式
    double a,b;
    scanf("%lf",&a);
    char flag=getchar();
    if(flag=='/') {
        scanf("%lf",&b);
        a=a/b;
    }
    return a;

}
//---------------------IO类----------------------//
//矩阵输入
void MatrixInput() {
    //// 赋值编号
    printf("请为要输入的矩阵赋予编号：");
    int inputOrder;
    scanf("%d",&inputOrder);
    // 判别是编号是否合法
    while (!(inputOrder>=0&&inputOrder<=MatrixCacheSize)) {
        printf("编号应该在[0,%d]范围内,请重新输入: ",MatrixCacheSize);
        scanf("%d",&inputOrder);
    }
    // 检测原位是否为空

    //// 输入尺寸
    int n,m;
    printf("请输入矩阵的行数和列数：");
    scanf("%d %d",&n,&m);
    printf("你的矩阵尺寸为%d×%d,请出逐行输入\n",n,m);

    //// 输入矩阵
    double **re;
    //初始化一维空间
    re=(double**)malloc(sizeof(double*)*n);
    //初始化二维空间并输入
    for(int i=0;i<n;i++) {
        re[i]=(double*)malloc(sizeof(double)*m);
        // for(int j=0;j<m;j++) scanf("%lf",&re[i][j]);
        for(int j=0;j<m;j++) re[i][j]=scanfFenShu();
    }

    storageMatrix(re,inputOrder,n,m);
    printf("输入完毕\n");
}
//矩阵输出
void MatrixOnput() {
    // 输入编号
    printf("请输入编号：");
    int order;
    scanf("%d",&order);
    while(!(order>=0&&order<=MatrixCacheSize&&ifCache[order])) {
        if(order<0||order>MatrixCacheSize) printf("编号不符合要求,");
        else printf("当前编号无内容,");
        printf("请重新输入:");
        scanf("%d",&order);
    }
    //展示内容
    printMatrix(order);
}
//---------------------计算类----------------------//
//矩阵乘法A*B
void MatrixMultiplication() {

    int a,b,c;
    printf("请输入a b c(a=b*c)\n");
    scanf("%d %d %d",&a,&b,&c);
    while(a>100||a<0||b>100||b<0||c>100||c<0) {
        printf("编号应该在[0,%d]范围内,请重新输入: ",MatrixCacheSize);
        scanf("%d %d %d",&a,&b,&c);
    }
    //////////////////////////////////////////////////////////////
    int n1,m1,n2,m2;//A的行数，A的列数，B的行数，B的列数
    n1=MatrixSizes[b][0];
    m1=MatrixSizes[b][1];
    n2=MatrixSizes[c][0];
    m2=MatrixSizes[c][1];

    double **x1=Cache[b];
    double **x2=Cache[c];
    /////////////////////////////////////////////

    //排查错误
    if(m1!=n2) {
        printf("这两个矩阵无法相乘");
        return;
    }

    //计算
    double **re;
    re=(double**)malloc(sizeof(double*)*n1);
    for(int i=0;i<n1;i++) {
        re[i]=(double*)malloc(sizeof(double)*m2);
        for(int j=0;j<m2;j++) {
            re[i][j]=0;
            for(int k=0;k<m1;k++) {
                re[i][j]+=x1[i][k]*x2[k][j];
            }
        }
    }

    //存储结果
    storageMatrix(re,a,n1,m2);
    //显示结果
    printMatrix(a);
}

//4 矩阵行变换
void RowTransformation() {
    printf("请输入要操作的矩阵编号：");
    int order;
    scanf("%d",&order);
    //////////////////////////////////////////////////////////////
    int n,m;
    n=MatrixSizes[order][0];
    m=MatrixSizes[order][1];
    double **x=Cache[order];
    /////////////////////////////////////////////

    while(1) {
        printMatrix(order);// 打印当前矩阵信息
        double Bjs,Jis;
        int Bj,Ji;
        printf("请输入变换内容a b c d (第a行等于本行乘以b加上c行乘以d)。输入-1退出\n");
        scanf("%d",&Bj);
        if(Bj==-1) break;
        //scanf("%lf %d %lf",&Bjs,&Ji,&Jis);
        Bjs=scanfFenShu();scanf("%d",&Ji);Jis=scanfFenShu();
        for(int i=0;i<m;i++) {
            x[Bj][i]=x[Bj][i]*Bjs+x[Ji][i]*Jis;
        }
    }
}