#pragma once

typedef double (*hfunk) (double, double, double);
typedef struct
{
	double x;
	double y;
}data;

int xcord(float x);//Функция для превращения х координаты графика в х координату экрана
int ycord(float y);//Функция для превращения у координаты графика в у координату экрана
void plot();//Функция для построения координатной плоскости
void graph(hfunk f, double a0, double a1);//Функция для построения графика
void pgraph(data coords[], int n);//Функция для построения графика по заданным данным
void movtoxy(int x, int y);//Функция для смещения курсора консоли
void xsector();//Функция для вывода одного сектора оси ох
void ysecror(int i);//Функция для вывода одного сектора оси оy

void movtoxy(int x, int y)
{
    printf("\033[%d;%dH", y, x);
}

void graph(hfunk f, double a0, double a1)
{
	float x;
	float y;
	float a=3;//Первая точко графика на оси абсцисс
	float b=9;//Последняя точка графика на оси абсцисс
	float h=0.01;//Шаг
	
	for(x=a;x<=b;x+=h)
	{
		y=f(x, a0, a1);
		movtoxy(xcord(x), ycord(y));
		printf("%c", 249);
	}
}

void pgraph(data coords[], int n)
{
	int i;
	for(i=0;i<n;i++)
	{
		movtoxy(xcord(coords[i].x), ycord(coords[i].y));
		printf("%c", 249);
	}
}

void plot()
{
	int i;
	
	printf(" 21%c\n", 194);
	for(i=0;i<=20;i++)
	   ysecror(i);
	   
	movtoxy(4, 107);
	for(i=0;i<9;i++)
	   xsector();
	printf("%c", 180);
	
	movtoxy(4, 108);
	for(i=0;i<=9;i++)
		printf("%-22d", i);
}

void xsector()
{
	printf("%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c",
		197, 196, 196, 196, 196, 196, 196, 196, 196, 196,
		196, 196, 196, 196, 196, 196, 196, 196, 196, 196,
		196, 196
		);	 
}

void ysecror(int i)
{
	printf("%4c\n", 179);
	printf("%4c\n", 179);
	printf("%4c\n", 179);
	printf("%4c\n", 179);
	printf("%3d%c\n", 20-i, 197);
}

int xcord(float x)
{
	return 22*x+5;
}

int ycord(float y)
{
	return 107-5*y;
}
