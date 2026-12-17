#include <stdio.h>
#include<stdlib.h>
#include<time.h>

//雷区最大尺寸（覆盖所有难度：简单9*9、中等16*16、困难30*16）
#define MAX_ROW 30 //最大显示行
#define MAX_COL 30 //最大显示列

#define ROWS  (MAX_ROW + 2)
#define COLS  (MAX_COL + 2)

//初始化棋盘
void InitBoard(char board[ROWS][COLS], int row, int col, char set);
//打印棋盘
void DisplayBoard(char board[ROWS][COLS], int row, int col);
//埋雷，mines为雷的数量
void SetMine(char board[ROWS][COLS], int row, int col, int mines);
//找雷，mines为雷的数量（判断胜利条件要用）
void FindMine(char mine[ROWS][COLS], char show[ROWS][COLS], int row, int col, int mines);

//计时：reset非0时重新开始计时，为0时显示已用时（秒）
void ShowElapsedTime(int reset);
//把(x,y)处的雷挪到其他空位置
void MoveMine(char mine[ROWS][COLS], int row, int col, int x, int y);