
#include <iostream>
using namespace std;
#define MAXN 100

struct NODE {
    char info;
    NODE* pNext;
};

NODE* CreateNode(char x) {
    NODE* p = new NODE;
    p->info = x;
    p->pNext = NULL;
    return p;
}
struct stack {
    NODE* top;
};
bool empty(const stack& s) {
    return (s.top == NULL);
}
void CreateEmptyStack(stack& s) {
    s.top = NULL;
}
void push(stack& s, char x) {
    NODE* p = CreateNode(x);
    if (s.top == NULL) s.top = p;
    else {
        p->pNext = s.top;
        s.top = p;
    }
}
void pop(stack& s) {
    if (s.top == NULL) return;
    NODE* p = s.top;
    s.top = s.top->pNext;
    delete p;
}
char& top(stack s) {
    return s.top->info;
}

void Input_infix(char infix[], int& ni)
{
    char k;
    cin >> k;
    ni = 0;
    while (k != '#')
    {
        infix[ni++] = k;
        cin >> k;
    }
}

int precedence(char c)
{
    if (c == '^')
        return 3;
    else if (c == '/' || c == '*')
        return 2;
    else if (c == '+' || c == '-')
        return 1;
    else
        return -1;
}
bool isOperator(char x) {
    return ((x == '-') || (x == '+') || (x == '*') || (x == '/') || (x == '^'));
}

void infix_to_postfix(char infix[], int ni, char postfix[], int& np )
{
    stack s;
    np = 0;
    for (int i = 0; i < ni; i++) {

        
         if (isdigit(infix[i]))
            postfix[np++] = infix[i];
         else if (infix[i] == '(')
                push(s, infix[i]);
       /* else if (isOperator(infix[i]))

        {
            while (!empty(s) && precedence(postfix[i]) <= precedence(top(s)))
            {
                postfix[np++] = top(s);
                pop(s);
            }
            push(s, infix[i]);
        }*/
         
        else if (infix[i] == ')')
        {
            while ( !empty(s) && top(s) != '(' )
            {
                postfix[np++] = top(s);
                pop(s);
            }
            pop(s);
        }
        
    
          
    }
    
   
   /* while (!empty(s) )
    {
        postfix[np++] = top(s);
        pop(s);
    }*/
    
}

void Output(char postfix[], int np)
{
    for (int i = 0; i < np; i++)
        cout << postfix[i] << " ";
}
int main() {
    char infix[MAXN], postfix[MAXN];
    int ni, np;

    Input_infix(infix, ni);

  infix_to_postfix(infix, ni, postfix, np);

  //Output(postfix, np);
  cout << np;
    
    return 0;
}
