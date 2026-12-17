#define _CRT_SECURE_NO_WARNINGS
#include "game.h"

void menu()//主菜单
{
	printf("------------------------\n");
	printf("-------1.开始游戏-------\n");
	printf("-------0.退出游戏-------\n");
	printf("------------------------\n");
}

typedef struct Difficulty
{
	int row;
	int col;
	int mines;
} Difficulty;

static const Difficulty g_difficulties[] =
{
	{ 9, 9, 10 },//简单
	{ 16, 16, 40 },//中等
	{ 16, 30, 99 }//困难：30列 * 16行
};

int ChooseDifficulty(void)//返回0~2，选择失败返回-1
{
	int input = 0;
	printf("请选择难度：\n");
	printf("1.简单 9*9 棋盘，10 个雷\n");
	printf("2.中等 16*16 棋盘，40 个雷\n");
	printf("3.困难 30*16 棋盘，99 个雷\n");
	printf("请输入您的选择: ");
	if (scanf("%d", &input) != 1)//输入结束
		return -1;
	if (input < 1 || input > 3)
		return -1;
	return input - 1;
}

void game(int row, int col, int mines) //扫雷游戏逻辑
{
	//游戏逻辑
	//初始化数组
	char mine[ROWS][COLS] = { 0 }; //雷区
	char show[ROWS][COLS] = { 0 }; //显示区
	
	//初始化雷区和显示区
	InitBoard(mine, ROWS, COLS, '0');//初始化为全0
	InitBoard(show, ROWS, COLS, '*');//初始化为全*
	
	//打印
	DisplayBoard(show, row, col);
	
	//埋雷
	SetMine(mine, row, col, mines);
	
	//排查雷
	FindMine(mine, show, row, col, mines);
}

void test()//选择菜单
{
	int input = 0;
	do {
		menu();
		printf("请输入您的选择: ");
		scanf("%d", &input);
		switch (input) {
		case 1:
		{
			//开始游戏，先选难度
			int level = ChooseDifficulty();
			if (level >= 0)
				game(g_difficulties[level].row, g_difficulties[level].col, g_difficulties[level].mines);
			else
				printf("难度选择错误\n");
			break;
		}
		case 0:
			printf("退出游戏\n");
			break;
		default:
			printf("错误，请重新输入\n");
			break;
		}
	} while (input);
}

int main() 
{
	srand((unsigned int)time(NULL));
	test();
	return 0;
}