#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>
#include <vector>
using namespace std;


#include <iostream>
#include <string.h>
using namespace std;
#define MAX 300


#include <iostream>
#include <string.h>
using namespace std;
#define MAX 300

void ChenChuoiTaiVitriK(char s[], char s1[], int k);
void Chuanhoa(char s[]);
int myStrlen(char s[], int k);
bool myStrcat(char s[], char s1[], char s2[]);
void myStrcpy(char s[], int vt, char s1[], int k);
int myStrstr(char s[], char s1[]);

int main()
{
	char s[MAX];

	cin.getline(s, MAX);

	char s1[MAX];
	
	myStrcpy(s1, 0, s, 0);
	Chuanhoa(s1);
	cout << s << endl << s1 << endl;
	

 	return 0;
}

int myStrlen(char s[], int k)
{
	int dem = 0;
	int i = k;
	while (s[i] != '\0')
	{
		dem++;
		i++;
	
	}
	return dem;
}
int myStrstr(char s[], char s1[])
{
	int length1 = myStrlen(s, 0);
	int length2 = myStrlen(s1, 0);
	if (length1 >= length2)
	{
		int dem = 0;
		for (int i = 0; i < length1; i++)
		{
			for (int j = 0; j < length2; j++)
			{
				if (s[i+j] == s1[j]) // do tung ki tu xem co khop voi s1 ko , vi du chao cac ban va chao thi se do tu c--> h --- > a --> o
					dem++;
				else
					dem = 0;
				if (dem == length2)
					return 1;
			}
		}
		
	}
	return -1;

}
	void myStrcpy(char s[], int vt, char s1[], int k)
	{

	for (int i = k; i < myStrlen(s1, 0)-k ; i++)
	{
		s[vt++] = s1[i]; 
	}
	s[vt] = '\0';

}
	void Chuanhoa(char s[])
	{
		for (int i = 1; i < myStrlen(s,0); i++)
		{
			for (int h = 1; h < myStrlen(s, 0); h++)
			{
				if ((s[i] == s[i - 1] and (s[i] == ' ' or s[i] == '.')) or (s[i] == '.' and s[i - 1] == ' '))
				{
					for (int j = i-1; j < myStrlen(s, 0); j++)
						s[j] = s[j + 1];
				}
			}
		}
		for (int i = 1; i < myStrlen(s, 0); i++)
		{
			for (int h = 1; h < myStrlen(s, 0); h++)
			{
				if ((int) s[i+1] >= 65 and (int) s[i+1] <= 90 and s[i-1] != '.')
				{
					for (int j = myStrlen(s, 0); j >= i+2; j--)
					{
						s[myStrlen(s, 0) + 1] = '\0';
						s[j] = s[j - 1];
						
					}
					s[i] = '.';
					s[i + 1] = ' ';
					
				}
			}
		}
		
	}
	/*void ChenChuoiTaiVitriK(char s[], char s1[], int k)
	{
		int vt = 0;
		for (int i = myStrlen(s,0) + 1 ; i < myStrlen(s, 0); i++)
		{
			s[
		}


	}*/