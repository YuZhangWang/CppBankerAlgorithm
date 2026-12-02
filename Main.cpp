/*
 * @author: YuZhangWang
 * @date: 2022-02-13 17:31:04
 * @link: https://yuzhang.wang/
 */

#include <stdio.h>
#include <conio.h>
#include <iostream>

using namespace std;
typedef struct ResourceMaximum  // 资源的最大需求量
{
    int MA;
    int MB;
    int MC;
} ResourceMaximum;
typedef struct ResourceAllocation  // 已分配的资源数
{
    int AA;
    int AB;
    int AC;
} ResourceAllocation;
typedef struct ResourceNeed  // 还需要的资源数
{
    int NA;
    int NB;
    int NC;
} ResourceNeed;
struct Available  // 可利用的资源量
{
    int AvA;
    int AvB;
    int AvC;
} Q;
struct Pr  // 定义一个结构
{
    char Name;
    ResourceMaximum ResourceMaximum;
    ResourceAllocation ResourceAllocation;
    ResourceNeed ResourceNeed;
    int Finishflag;
} P[5];
char Na[5];

void Init()  // 读入文件"input.txt"
{
    cout << "各进程还需要的资源数NEED：" << endl;
    FILE* Fp;
    Fp = fopen("input.txt", "r+");  // 打开文件"input.txt"
    for (int I = 0; I < 5; I++)
    {
        fscanf(Fp, "%c%d%d%d%d%d%d\n", &P[I].Name, &P[I].ResourceMaximum.MA, &P[I].ResourceMaximum.MB,
               &P[I].ResourceMaximum.MC, &P[I].ResourceAllocation.AA, &P[I].ResourceAllocation.AB,
               &P[I].ResourceAllocation.AC);
        P[I].ResourceNeed.NA = P[I].ResourceMaximum.MA - P[I].ResourceAllocation.AA;
        P[I].ResourceNeed.NB = P[I].ResourceMaximum.MB - P[I].ResourceAllocation.AB;
        P[I].ResourceNeed.NC = P[I].ResourceMaximum.MC - P[I].ResourceAllocation.AC;
        cout << P[I].Name << ": " << P[I].ResourceNeed.NA << " " << P[I].ResourceNeed.NB << " " << P[I].ResourceNeed.NC
             << endl;
    }
    fclose(Fp);  // 关闭文件
}

int Fenpei()  // 分配资源
{
    cout << "Available:";
    cout << Q.AvA << " " << Q.AvB << " " << Q.AvC << endl;
    int Finishcnt = 0, K = 0, Count = 0;
    for (int J = 0; J < 5; J++)
    {
        P[J].Finishflag = 0;
    }
    while (Finishcnt < 5)
    {
        for (int I = 0; I < 5; I++)
        {
            if (P[I].Finishflag == 0 && Q.AvA >= P[I].ResourceNeed.NA && Q.AvB >= P[I].ResourceNeed.NB &&
                Q.AvC >= P[I].ResourceNeed.NC)
            {
                Q.AvA += P[I].ResourceAllocation.AA;
                Q.AvB += P[I].ResourceAllocation.AB;
                Q.AvC += P[I].ResourceAllocation.AC;
                P[I].Finishflag = 1;
                Finishcnt++;
                Na[K++] = P[I].Name;
                break;
            }
        }
        Count++;  // 禁止循环过多
        if (Count > 5)
        {
            return 0;
        }
    }
    return 1;
}

int Shq()  // 申请资源
{
    int M = 0, I = 0, J = 0, K = 0;  // m为进程号; i,j,k为申请的三类资源数
    cout << "请输入进程号和请求资源的数目!" << endl;
    cout << "如：进程号 资源A B C" << endl;
    cout << "      0        2 0 2" << endl;
    cin >> M >> I >> J >> K;
    if (I <= P[M].ResourceNeed.NA && J <= P[M].ResourceNeed.NB && K <= P[M].ResourceNeed.NC)
    {
        if (I <= Q.AvA && J <= Q.AvB && K <= Q.AvC)
        {
            P[M].ResourceAllocation.AA += I;
            P[M].ResourceAllocation.AB += J;
            P[M].ResourceAllocation.AC += K;
            P[M].ResourceNeed.NA = P[M].ResourceMaximum.MA - P[M].ResourceAllocation.AA;
            P[M].ResourceNeed.NB = P[M].ResourceMaximum.MB - P[M].ResourceAllocation.AB;
            P[M].ResourceNeed.NC = P[M].ResourceMaximum.MC - P[M].ResourceAllocation.AC;
            cout << "各进程还需要的资源数NEED:" << '\n';
            for (int W = 0; W < 5; W++)
            {
                cout << P[W].Name << ": " << P[W].ResourceNeed.NA << " " << P[W].ResourceNeed.NB << " "
                     << P[W].ResourceNeed.NC << endl;
            }
            return 1;
        }
        else
        {
            cout << "Request>Available让进程" << M << "等待......" << endl;
        }
    }
    else
    {
        cout << "Request>ResourceNeed,让进程" << M << "等待......" << endl;
    }
    return 0;
}

int main()
{
    int Flag;
    char C;
    cout << "            /******** 银  行  家  算  法********/  " << endl;
    cout << "确认已经在\"input.txt\"文档中正确输入各进程的有关信息后按回车键" << endl;
    getch();
    Init();
    Q.AvA = 10;  // 各种资源的数量
    Q.AvB = 5;
    Q.AvC = 7;
    while (Flag)
    {
        for (int I = 0; I < 5; I++)
        {
            Q.AvA -= P[I].ResourceAllocation.AA;
            Q.AvB -= P[I].ResourceAllocation.AB;
            Q.AvC -= P[I].ResourceAllocation.AC;
        }
        if (Fenpei())
        {
            cout << "这样配置资源是安全的!" << endl;
            cout << "其安全序列是：  ";
            for (int K = 0; K < 5; K++)
            {
                cout << "-->" << Na[K];
            }
            cout << endl;
            cout << "有进程发出Request请求向量吗?(Enter y or Y)" << endl;
            cout << endl;
            C = getch();
            if (C == 'y' || C == 'Y')
            {
                if (Shq())
                {
                    continue;
                }
                else
                {
                    break;
                }
            }
            else
            {
                Flag = 0;
            }
        }
        else
        {
            Flag = 0;
            cout << "不安全!!!" << endl;
        }
    }
}