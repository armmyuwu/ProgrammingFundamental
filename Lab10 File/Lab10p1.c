#include<stdio.h>
int main()
{ 
    FILE *fp;
    fp = fopen("C:/Windows/Temp/test.txt","r");
    if (fp == NULL)
        printf("Error \nCannot open file\n"); 
    else printf("Can open file\n"); 
    return 0;
}