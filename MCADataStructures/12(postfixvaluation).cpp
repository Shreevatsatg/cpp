#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<math.h>

#define MAX 100

int stack[MAX];
int top =-1;

//push operation
void push(int value)
{if (top==MAX-1)
    {
        printf("stack overflow\n");
        return;
    }
    top++;
    stack[top]=value;
}

//pop operation
int pop()
{
    if (top==-1)
    {
        printf("stack underflow\n");
        return -1;
    }
    int value=stack[top];
    top--;
    return value;
    
}

//postfix evaluation
int evaluatepostfix(char postfix[])
{
    int i;
    int operand1,operand2, result;
    char symbol;

    for(i=0;postfix[i] !='\0';i++)
    {
        symbol =postfix[i];
        //ignore spaces
        if(symbol ==' ' || symbol =='\t')
            continue;

            if(isdigit((unsigned char)symbol))
            {
                push(symbol -'0');
            }

            //if symbol is an operator
            else{
                if(top < 1)
                {
                    printf("invalid postfix expression\n");
                    exit(1);
                }
                operand2=pop();
                operand1=pop();

                switch(symbol)
                {
                    case '+':
                        result=operand1+operand2;
                        break;
                    case '-':
                        result=operand1-operand2;
                        break;
                     case '*':
                        result=operand1*operand2;
                        break;
                    case '/':
                        if(operand2==0){
                            printf("division by zero\n");
                            exit(1);
                        }
                        result =operand1/operand2;
                        break;
                    case '%':
                        if(operand2==0)
                        {
                            printf("modulus by zero\n");
                            exit(1);
                        }
                        result=operand1 % operand2;
                        break;
                    case '^':
                        if(operand2 >= 0)
                        {
                            result = 1;
                            for(int k = 0; k < operand2; k++)
                                result *= operand1;
                        }
                        else
                        {
                            result = (int)pow(operand1, operand2);
                        }
                        break;
                    default:
                        printf("invalid operator\n");
                        exit(1);
                }
                //push intermidiate result
                push(result);
            }
    }
    //check for a valid expression
    if(top!=0)
    {
        printf("invalid postfix expression\n");
        exit(1);
    }
    return pop();
}
//main function
int main(){
    char postfix[MAX];
    int result;
    printf("Enter postfix expression: ");
    fgets(postfix,MAX,stdin);

    //remove newline character
    for(int i=0;postfix[i]!='\0';i++)
    {
        if(postfix[i]=='\n')
        {
            postfix[i]='\0';
            break;
        }
    }
    result=evaluatepostfix(postfix);
    printf("result = %d\n",result);
    return 0;
}