#define _CRT_SECURE_NO_WARNINGS
#include"game.h"

void InitBoard(char board[ROWS][COLS], int row, int col,char set) //初始化棋盘
{
	for (int i = 0; i < row; i++)
	{
		for (int j = 0; j < col; j++)
		{
			board[i][j] = set;
		}
	}
}

void DisplayBoard(char board[ROWS][COLS], int row, int col)//打印棋盘
{
	printf("----------扫雷----------\n");
	for (int i = 0; i <= col; i++)
	{
		printf("%d ", i);
	}
	printf("\n");

	for (int i = 1; i <= row; i++)
	{
		printf("%d ", i);
		for (int j = 1; j <= col; j++)
		{
			printf("%c ", board[i][j]);
		}
		printf("\n");
	}
}

void SetMine(char board[ROWS][COLS], int row, int col, int mines)//埋雷
{
	int count = mines; //雷的数量
	while (count)
	{
		int x = rand() % row + 1; //随机行
		int y = rand() % col + 1; //随机列
		if (board[x][y] == '0')//如果当前位置不是雷，就布置
		{
			board[x][y] = '1';
			count--;
		}
	}
}

static int GetMineCount(char mine[ROWS][COLS], int x, int y)
{
	//周围8格的雷个数
	return mine[x - 1][y - 1] + mine[x][y - 1] + mine[x + 1][y - 1]
		+ mine[x - 1][y] + mine[x + 1][y]
		+ mine[x - 1][y + 1] + mine[x][y + 1] + mine[x + 1][y + 1]
		- 8 * '0';
}

//----------------- 计时模块 -----------------
void ShowElapsedTime(int reset)//reset为1时重新计时，为0时显示已用时
{
	static time_t start = 0;//计时起点，只在本函数内可见
	if (reset)
	{
		start = time(NULL);
		return;
	}
	printf("已用时：%d 秒\n", (int)(time(NULL) - start));
}

//----------------- 排雷保护 -----------------
void MoveMine(char mine[ROWS][COLS], int row, int col, int x, int y)//把(x,y)处的雷挪到其他空位置
{
	if (mine[x][y] != '1')//该位置本来就不是雷，直接返回
		return;
	int i = 0;
	int j = 0;
	do
	{
		i = rand() % row + 1;
		j = rand() % col + 1;
	} while (mine[i][j] == '1' || (i == x && j == y));
	mine[i][j] = '1';
	mine[x][y] = '0';
}

void FindMine(char mine[ROWS][COLS], char show[ROWS][COLS], int row, int col, int mines)//找雷
{
	int x = 0, y = 0;
	int win = 0;
	int first = 1;//标记是否第一次排雷
	int r = 0;//scanf的返回值
	int mark = 0;//1表示本次输入是标记雷
	ShowElapsedTime(1);//开始计时
	while (win < row * col - mines)
	{
		printf("输入坐标（行号前加负号为标记雷）：");
		mark = 0;
		r = scanf("%d%d", &x, &y);
		if (r != 2)//输入结束
			break;
		if (x < 0)//负的行号表示标记/取消标记
		{
			x = -x;
			mark = 1;
		}
		if (x >= 1 && x <= row && y >= 1 && y <= col)//该坐标有没有超出棋盘范围 
		{
			if (mark)//标记或取消标记
			{
				if (show[x][y] == '*')
					show[x][y] = '#';
				else if (show[x][y] == '#')
					show[x][y] = '*';
				else
				{
					printf("该位置已经翻开，不能标记\n");
					continue;
				}
				DisplayBoard(show, row, col);
			}
			else if (show[x][y] == '*')//该坐标是否被排查过 
			{
				if (first && mine[x][y] == '1')//第一次排雷踩到雷,把雷挪到别处
					MoveMine(mine, row, col, x, y);
				first = 0;
				if (mine[x][y] == '0')//该坐标是不是雷 
				{
					int count = GetMineCount(mine,x,y);//统计坐标x,y周围8格雷的数量
					show[x][y] = count + '0';
					DisplayBoard(show, row, col);
					ShowElapsedTime(0);//显示当前已用时间
					win++;
				}
				else
				{
					printf("你踩到雷了,游戏结束\n");
					ShowElapsedTime(0);//显示本局总用时
					printf("以下是雷的位置\n");
					DisplayBoard(mine, row, col);
					break;
				}
			}
			else if (show[x][y] == '#')
				printf("该位置已被标记，请先取消标记再排雷\n");
			else
				printf("这个位置查过了\n");
		}
		else
			printf("输入的坐标超出范围，请重新输入\n");
	}
	if (win == row * col - mines)
		printf("你赢了\n");
}