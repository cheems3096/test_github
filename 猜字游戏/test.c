#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<time.h>
#include<stdlib.h>

void menu()//菜单函数
{
	printf("------------------------------\n");
	printf("----------1.开始游戏----------\n");
	printf("----------0.退出游戏----------\n");
	printf("------------------------------\n");
}

void game()
{
	//1.生成1-100之间的随机数
	int i = rand() % 100 + 1;
	int guess = 0;
	int count = 0;//已猜次数
	time_t start = time(NULL);//记录游戏开始时间
	//2.猜数字
	printf("数字1~100，你只有5次机会\n");
	while (count < 5)
	{
		printf("请猜数字（第%d次）：", count + 1);
		scanf("%d", &guess);
		count++;
		printf("当前已用时：%d秒\n", (int)(time(NULL) - start));
		if (guess > i)
			printf("猜大了，数字比%d小\n", guess);
		else if (guess < i)
			printf("猜小了，数字比%d大\n", guess);
		else
		{
			printf("恭喜你，猜对了,随机数是%d\n", i);
			printf("你一共猜了%d次\n", count);
			return;
		}
	}
	printf("很遗憾，5次机会已用完，游戏失败，随机数是%d\n", i);
}

int main()
{
	int choose = 0;//选择变量
	srand((unsigned int)time(NULL));//设置随机数种子
	do
	{
		//打印菜单
		menu();
		printf("请选择：1.开始游戏 0.退出游戏\n");
		scanf("%d", &choose);
		switch (choose)
		{
		case 1:
			//游戏过程
			game();
			break;
		case 0:
			printf("退出游戏\n");
			break;
		default:
			printf("输入错误，请重新输入\n");
			break;
		}
	}
	while (choose);
	return 0;
}