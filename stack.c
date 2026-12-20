#include<stdio.h>

int stack[10];
int max_size=3;
int top=-1;
void push(int value)
{
     if(top+1>=max_size)
     {
         printf("Overflow\n");
     }
     else
     {
         top++;
         stack[top]=value;
     }
}
void pop()
{
    if(top<0)
    {
        printf("Underflow\n");
    }
    else
    {
        top--;
    }
}
int print_top()
{
    printf("%d\n", stack[top]);
    return stack[top];
};
int main()

{
    push(10);
    push(20);
    push(30);
    pop();
    pop();
    pop();
    pop();
    push(40);
    print_top();
    //for()
}