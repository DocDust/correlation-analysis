#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <conio.h>
#include <math.h>
#include <windows.h>
#include "Graphics.h"

typedef double (*funk) (double);

void Output(data coords[], int n);//Функция для вывода данных в виде таблицы
int Read(data coords[], FILE *f);//Функция для чтения данных из файла
void Sort(data coords[], int n);//Функция для сортировки элементов массива
double sredx(data coords[], int n);//Функция для вычисления среднего арифметического значений x
double sredy(data coords[], int n);//Функция для вычисления среднего арифметического значений y
double dispx(data coords[], double sred, int n);//Функция для вычисления дисперсии x
double dispy(data coords[], double sred, int n);//Функция для вычисления дисперсии y
double disp2(data coords[], double a0, double a1, int n, hfunk f);//Функция для вычисления дисперсий заданных функций
double sum(data coords[], double xsred, double ysred, int n);//Функция для поиска суммы произведений отклонений от среднего
double g1(double x);//Нелинейная часть первой заданной функции
double g2(double x);//Нелинейная часть второй заданной функции
double f1(double x, double a0, double a1);//Первая заданная функция
double f2(double x, double a0, double a1);//Вторая заданная функция
double a0(data coords[], int n, funk f);//Функция для вычисления а0
double a1(data coords[], int n, funk f);//Функция для вычисления а1
void Save(double F1, double F2, double r, double a01, double a11, double a02, double a12, FILE *o);//Функция для вывода результатов работы программы в текстовый файл
int menu();//Функция для фызова меню
void menu1();//Функция для отрисовки меню с выбранным пунктом выход
void menu2();//Функция для отрисовки меню с выбранным пунктом посмотреть данные
void menu3();//Функция для отрисовки меню с выбранным пунктом посмотреть график
void header();//Функция для вывода шапки таблицы
void sector();//Функция для вывода сектора таблицы
void footer();//Функция для вывода нижнего колонтитула таблицы

int main()
{
	int b=2;//Выбранный пункт меню
	int n;//Число строк со значениями в файле
	data coords[75];//Структура с считываемыми переменными
	int i;//Параметр цикла
	char namef[20];//Имя файла
	FILE *f;//Переменная для файла с входными данными
	FILE *o;//Переменная для файла с выходными данными
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	double xsred;//Среднее значение х
	double ysred;//Среднее значение у
	double xdisp;//Дисперсия х
	double ydisp;//Дисперсия у
	double xy;//Сумма произведений отклонений от среднего для х и у
	double r;//Коэффициент парной корреляции
	double a01, a11;//Параметры первой функции
	double a02, a12;//Параметры второй функции
	double F1, F2;//Коэффициенты Фишера для заданных функций
	
	puts("Введите имя файла(zp1.txt или zp2.txt)");
	gets(namef);
	
	if((f=fopen(namef,"r"))==NULL)//Проверка на существование файла
		puts("Ошибка: файла с таким именем не существует");
	else
{
	
	puts("Файл открыт");
	
	n=Read(coords, f);//т.к. по завершению цикла j=количество всех строк со значениями в файле
	
	Sort(coords, n);
	
	xsred=sredx(coords, n);//Вычисляем среднее значение х через функцию sredx
	ysred=sredy(coords, n);//Вычисляем среднее значение у через функцию sredy
	
	xdisp=dispx(coords, xsred, n);//Вычисляем дисперсию для х
	ydisp=dispy(coords, ysred, n);//Вычисляем дисперсию для у
	
	xy=sum(coords, xsred, ysred, n);//Вычисляем сумму произведений отклонений от среднего для х и у
	
	r=xy/((n-1)*sqrt(xdisp)*sqrt(ydisp));//Вычисляем коэффициент парной корреляции
	
	if(fabs(r)<0.5)
	{
	   printf("Функциональная зависимость между фактором и результатом отсутствует");
   	   o = fopen("output.txt", "w");
	   fprintf(o, "There is no functional relationship between the factor and the result");
    }
    else
{
	a01=a0(coords, n, g1);//Вычисляем у пересечения и
	a11=a1(coords, n, g1);//коэффициенты нелинейной части
	a02=a0(coords, n, g2);//для заданных функций
	a12=a1(coords, n, g2);
	
	F1=ydisp/disp2(coords, a01, a11, n, f1);//Вычисляем коэффициенты
	F2=ydisp/disp2(coords, a02, a12, n, f2);//Фишера для заданных функций
	
	Save(F1, F2, r, a01, a11, a02, a12, o);
	
	while(b!=1)
	{
		
		switch(b)
		{
			case 1:
				break;
				
			case 2:
                
                Output(coords, n);
				
	            printf("Коэффициент парной корреляции введённых данных равен %lf\n\n", r);
	            
	            printf("Y пересечение для первой функиции равно %lf\n", a01);
	        	printf("Коэффициент нелинейной части для первой функиции равен %lf\n\n", a11);
	
	        	printf("Y пересечение для второй функиции равно %lf\n", a02);
	        	printf("Коэффициент нелинейной части для второй функиции равен %lf\n\n", a12);
	
	        	printf("Коэффициент Фишера первой функиции равен %lf\n", F1);
	        	printf("Коэффициент Фишера второй функиции равен %lf\n\n", F2);
	
	        	if(F1>F2)
	          	 printf("Для описания данной регрессионной последовательности лучше подходит первая функция\n\n");
	        	else
	           	printf("Для описания данной регрессионной последовательности лучше подходит вторая функция\n\n");
	            break;
	            
	        case 3:
	        	
	        	printf("годовая прибыль ресторана (млн.р.)\n");
	        	plot();
	        	movtoxy(71, 109);
	            printf("фонд заработной платы обслуживающего персонала (млн.р.)");

	        	SetConsoleTextAttribute(hConsole, 1);
	            graph(f1, a01, a11);
	
            	SetConsoleTextAttribute(hConsole, 5);
            	graph(f2, a02, a12); 
            	
            	SetConsoleTextAttribute(hConsole, 10);
            	pgraph(coords, n);
	           	
	           	movtoxy(0, 160);
	           	
	           	SetConsoleTextAttribute(hConsole, 1);
	           	printf("\n\n%c", 254);
	           	SetConsoleTextAttribute(hConsole, 15);
	           	printf(" - Первая функция\n");
	           	
	           	SetConsoleTextAttribute(hConsole, 5);
	           	printf("%c", 254);
	           	SetConsoleTextAttribute(hConsole, 15);
	           	printf(" - Вторая функция\n");
	           	
	           	SetConsoleTextAttribute(hConsole, 10);
	           	printf("%c", 254);
	           	SetConsoleTextAttribute(hConsole, 15);
	           	printf(" - Исходные данные\n\n");
	           	
	        	break;
				
		}
		b=menu();
		system("cls");
	}
	
}
}
	fclose(f);
	return 0;
}

void Save(double F1, double F2, double r, double a01, double a11, double a02, double a12, FILE *o)
{
   	o = fopen("output.txt", "w");
    fprintf(o, "The pairwise correlation coefficient of the input data is %lf\n\n", r);

	fprintf(o, "The Y intercept for the first function is %lf\n\n", a01);
	fprintf(o, "The nonlinear part coefficient for the first function is %lf\n\n", a11);

	fprintf(o, "The Y intercept for the second function is %lf\n\n", a02);
	fprintf(o, "The nonlinear part coefficient for the second function is %lf\n\n", a12);

	fprintf(o, "The Fisher coefficient of the first function is %lf\n\n", F1);
	fprintf(o, "The Fisher coefficient of the second function is %lf\n\n", F2);

	if (F1 > F2)
	    fprintf(o, "The first function is better suited to describe this regression sequence\n\n");
	else
	    fprintf(o, "The second function is better suited to describe this regression sequence\n\n");
}

void Output(data coords[], int n)
{
	int i;
	
	header();
	for(i=0;i<n;i++)
	{
	   sector();
	   printf("%c%-3d%c       %-11.1f%c       %-11.1f%c\n", 186, i+1, 186, coords[i].x, 186, coords[i].y, 186);
	}
	footer();
}

int Read(data coords[], FILE *f)
{
	int i, j;//Параметры циклов
	char s[100];//Очередная строка файла
	char a = ';';
	char *p;//p - позиция символа ";" в строке
	
	fgets(s, 100, f);//Читаем первую строку для смещения указателя на вторую
	
	j=0;
	while(!feof(f))//Пока не конец файла
	{
		fgets(s, 100, f);//Перемущаем строку с данными в строку s
		
		i=0;
		while(s[i]!='\0')//Пока строка не закончилась
		{
			if(s[i]==',')s[i]='.';
			i++;
		}
		
		p=strchr(s,a);//Находим адрес первой ';' в строке s
		if(p)//Если позиция ';' найдена
		{
			coords[j].x=atof(&s[p-s+1]);//Преобразуем х из строки в число и присваиваем его значение q1
			
			p=strchr(&s[p-s+1],a);//Запускаем поиск ';' после первой ';' чтобы найти адрес второй ';'
			
			coords[j].y=atof(&s[p-s+1]);//Преобразуем у из строки в число и присваиваем его значение q2

			j++;
		}
	}
	return j;
}

double sredx(data coords[], int n)//Функция для вычисления среднего арифметического значений x
{
	int i;
	double sred=0;
	
	for(i=0;i<n;i++)
		sred=sred+coords[i].x;

	sred=sred/n;
	
	return sred;
}

double sredy(data coords[], int n)//Функция для вычисления среднего арифметического значений y
{
	int i;
	double sred=0;
	
	for(i=0;i<n;i++)
		sred=sred+coords[i].y;

	sred=sred/n;
	
	return sred;
}

double dispx(data coords[], double sred, int n)//Функция для вычисления дисперсии x
{
	int i;
	double disp=0;
	
	for(i=0;i<n;i++)
		disp=disp+((coords[i].x-sred)*(coords[i].x-sred));
	disp=disp/(n-1);
	
	return disp;
}

double dispy(data coords[], double sred, int n)//Функция для вычисления дисперсии y
{
	int i;
	double disp=0;
	
	for(i=0;i<n;i++)
		disp=disp+((coords[i].y-sred)*(coords[i].y-sred));
	disp=disp/(n-1);
	
	return disp;
}

double disp2(data coords[], double a0, double a1, int n, hfunk f)//Функция для вычисления дисперсий заданных функций
{
	int i;
	double disp2=0;
	
	for(i=0;i<n;i++)
		disp2=disp2+((coords[i].y-f(coords[i].x, a0, a1))*(coords[i].y-f(coords[i].x, a0, a1)));
	disp2=disp2/(n-1);
	return disp2;
}

double sum(data coords[], double xsred, double ysred, int n)//Функция для поиска суммы произведений отклонений от среднего
{
	int i;
	double sum=0;
	
	for(i=0;i<n;i++)
		sum=sum+((coords[i].x-xsred)*(coords[i].y-ysred));
	
	return sum;
}

double g1(double x)//Нелинейная часть первой заданной функции
{
	x=log(x)/x/x;
	return x;
}

double g2(double x)//Нелинейная часть второй заданной функции
{
	x=log(x)*sqrt(x);
	return x;
}

double f1(double x, double a0, double a1)//Первая заданная функция
{
	return a0+a1*log(x)/x/x;
}

double f2(double x, double a0, double a1)//Вторая заданная функция
{
	return a0+a1*log(x)*sqrt(x);
}

double a0(data coords[], int n, funk f)//Функция для вычисления а0
{
	int i;
	double ysum=0;//Сумма значений у
	double xsum=0;//Сумма значений нелинейной части заданной функции
	double x2sum=0;//Сумма квадратов значений нелинейной части заданной функции
	double xysum=0;//Сумма произведений значений у и значений нелинейной части заданной функции
	double a0;//Искомый коэффициент
	
	for(i=0;i<n;i++)//Вычисляем сумму значений у
		ysum=ysum+coords[i].y;
	
	for(i=0;i<n;i++)//Вычисляем сумму значений нелинейной части заданной функции
		xsum=xsum+f(coords[i].x);
	
	for(i=0;i<n;i++)//Вычисляем сумму квадратов значений нелинейной части заданной функции
		x2sum=x2sum+(f(coords[i].x)*f(coords[i].x));
		
	for(i=0;i<n;i++)//Вычисляем сумму произведений значений у и значений нелинейной части заданной функции
		xysum=xysum+(coords[i].y*f(coords[i].x));
		
	a0=((ysum*x2sum)-(xsum*xysum))/((n*x2sum-(xsum*xsum)));//Вычисляем а0
	
	return a0;
}

double a1(data coords[], int n, funk f)//Функция для вычисления а1
{
	int i;
	double ysum=0;//Сумма значений у
	double xsum=0;//Сумма значений нелинейной части заданной функции
	double x2sum=0;//Сумма квадратов значений нелинейной части заданной функции
	double xysum=0;//Сумма произведений значений у и значений нелинейной части заданной функции
	double a1;//Искомый коэффициент
	
	for(i=0;i<n;i++)//Вычисляем сумму значений у
		ysum=ysum+coords[i].y;
	
	for(i=0;i<n;i++)//Вычисляем сумму значений нелинейной части заданной функции
		xsum=xsum+f(coords[i].x);
	
	for(i=0;i<n;i++)//Вычисляем сумму квадратов значений нелинейной части заданной функции
		x2sum=x2sum+(f(coords[i].x)*f(coords[i].x));
		
	for(i=0;i<n;i++)//Вычисляем сумму произведений значений у и значений нелинейной части заданной функции
		xysum=xysum+(coords[i].y*f(coords[i].x));
		
	a1=(((n*xysum)-(xsum*ysum))/((n*x2sum-(xsum*xsum))));//Вычисляем а1
	
	return a1;
}

void Sort(data coords[], int n)
{
     int i,j;
     data temp;
    for ( i = 0; i < n - 1; i++) 
        for (j = 0; j < n - i - 1; j++) 
            if (coords[j].x > coords[j + 1].x) 
            {
                temp = coords[j];
                coords[j] = coords[j + 1];
                coords[j + 1] = temp;
            }
}

int menu()
{
	int a=1;
	char key;
	
	while(key!=13)
	{

		printf("\r");
		
		switch(a)
		{
			case 1:
				menu1();
				break;
			
			case 2:
				menu2();
				break;
				
			case 3:
				menu3();
				break;
		}
		
		key = _getch();
		
		if(key==77)a++;
		if(key==75)a--;
		
		if(a>3)a=1;
		if(a<1)a=3;
	}
	return a;
}

void menu1()
{
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	
	SetConsoleTextAttribute(hConsole, 240);
	printf("Выйти ");
	
	SetConsoleTextAttribute(hConsole, 15);
	printf("Открыть данные ");
	
	
	printf("Открыть график ");
}

void menu2()
{
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	
	printf("Выйти ");
	
	SetConsoleTextAttribute(hConsole, 240);
	printf("Открыть данные ");
	
	SetConsoleTextAttribute(hConsole, 15);
	printf("Открыть график ");
}

void menu3()
{
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	
	printf("Выйти ");
	

	printf("Открыть данные ");
	
	SetConsoleTextAttribute(hConsole, 240);
	printf("Открыть график ");
	SetConsoleTextAttribute(hConsole, 15);
}

void header()
{
	printf("%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c\n",
	       201, 205, 205, 205, 203, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205,
		   205, 205, 205, 205, 205, 203, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205,
		   205, 205, 205, 205, 205, 205, 187);
		   
	printf("%c   %c   x - фонд зп    %c   y - годовая    %c\n",
	       186, 186, 186, 186);
	       
	printf("%c n %c  обслуживающего  %c     прибыль      %c\n",
	       186, 186, 186, 186);
	       
	printf("%c   %cперсонала (млн.р.)%cресторана (млн.р.)%c\n",
	       186, 186, 186, 186);
}

void sector()
{
	printf("%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c\n",
	       204, 205, 205, 205, 206, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205,
		   205, 205, 205, 205, 205, 206, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205,
		   205, 205, 205, 205, 205, 205, 185);
}

void footer()
{
	printf("%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c\n",
	       200, 205, 205, 205, 202, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205,
		   205, 205, 205, 205, 205, 202, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205, 205,
		   205, 205, 205, 205, 205, 205, 188);
}
