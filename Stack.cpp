#include <iostream>
#include <stack>
#include <string>
#include <cctype>
#include <algorithm>
#include <math.h>
using namespace std;

//OPERATOR PRIORITY
int precedence(char op){
    if(op == '^') return 3;
    if(op == '/' || op == '*') return 2;
    if(op == '+' || op == '-') return 1;
    return 0;
}

//CHECK IF A CHARACTER IS AN OPERATOR
bool isOperator(char c){
    return (c == '*' || c == '/' || c == '+' || c == '-' || c == '^');
}

//INFIX -> POSTFIX
/*
I add the numbers directly to the postfix expression and 
keep the operators in the stack. When I first encounter a '(', 
I push it onto the stack. Later, when I encounter a ')', 
I pop operators from the stack and add them to the postfix 
expression until I find the matching '('. Once the loop ends, 
I discard this '(' as well. Finally, using a while loop, 
I append all remaining operators in the stack to the postfix expression.
*/
string infixToPostfix(string infix){
    stack<char> s;
    string postfix;
     for(char c : infix){
        if(isdigit(c))
            postfix += c;
        else if(c == '(')
            s.push(c);
        else if(c == ')'){
            while(!s.empty() && s.top() != '('){
                postfix += s.top();
                s.pop(); 
            }
            s.pop();
        }
        else if(isOperator(c)){
            while(!s.empty() && precedence(s.top()) >= precedence(c)){
                postfix += s.top();
                s.pop();
            }
            s.push(c);
        }
     }
     while(!s.empty()){
        postfix += s.top();
        s.pop();
     }
     return postfix;
}

//EVULATED POSTFIX
int evaluatePostfix(string postfix){
    stack<int> s;

    for(char c : postfix){
        if(isdigit(c))
            s.push(c - '0');//to convert a string expression to a number
        else{
            int b = s.top();s.pop();
            int a = s.top();s.pop();

            switch(c){
                case '+' : s.push(a + b);   break;
                case '-' : s.push(a - b);   break;
                case '*' : s.push(a * b);   break;
                case '/' : s.push(a / b);   break;
                case '^' : s.push(pow(a,b));break;    
            }
        }
    }
    return s.top();
}

//INFIX -> PREFIX
/*
The → infix → postfix algorithm is more common and easier.
Instead of directly writing an algorithm for the prefix, 
inverting the infix, correcting the parentheses, converting it 
to postfix and then inverting it again gives → prefix.
*/
string infixToPrefix(string infix){
    reverse(infix.begin(),infix.end());

    for(int i = 0; i < infix.length(); ++i){
        if(infix[i] == '(') infix[i] = ')';
        else if(infix[i] == ')') infix[i] = '(';
    }

    string postfix = infixToPostfix(infix);
    reverse(postfix.begin(),postfix.end());
    return postfix;
}
int main() {
    string infix = "5+2*3";

    string postfix = infixToPostfix(infix);
    cout << "Infix: " << infix << endl;
    cout << "Postfix: " << postfix << endl;
    cout << "Prefix: " << infixToPrefix(infix) << endl;
    cout << "Postfix Evaluated: " << evaluatePostfix(postfix) << endl;

    return 0;
}