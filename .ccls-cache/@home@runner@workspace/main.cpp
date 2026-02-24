
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct nodetype
{
    int coeff;//front number
    int exp;
    nodetype *next;
};

class equation
{
private:
    nodetype *begin, *last;

public:
    //Default constructor
    equation(){
        begin = new nodetype;
        begin->next = NULL;
        last = begin;
    }

    // Method to insert an item in the linked list in a sorted order
    void insertitem(nodetype temp){
        nodetype *hold = new nodetype;
        hold->coeff = temp.coeff;
        hold->exp = temp.exp;
        hold->next = NULL;

        nodetype *present = begin;
        while(present->next != NULL && present->next->exp > hold->exp){//ordering items as they are coming in
            present = present->next;
        }

        if(present->next != NULL && present->next->exp == hold->exp){ //combining liked terms
            present->next->coeff += hold->coeff;
            if(present->next->coeff == 0) { //skips 0's and deletes the next node to come in as its pushed into present
                nodetype *tempNode = present->next;
                present->next = tempNode->next;
                delete tempNode;
            }
            delete hold;// clearing hold off
        }else{
            hold->next = present->next;//loads next in other missing case
            present->next = hold;
        }
    }

    // Corrected readval implementation
    void readval(ifstream &fin, equation equation[]){
        nodetype node;
        char read;
        string whole = "";
        bool hasX = false;
        bool readingExp = false;
        bool negative = false;
        int pos = 0;

        node = {0, 0, nullptr};

        while (fin.get(read)) {//reads file into read char for comparisons
            if (read == ' ') continue;//helps with space buffer issue with + & -

            if (read == '+' || read == '-') {//check for plus or minus
                if (!whole.empty() || hasX) {
                    if (hasX) {//if x is present do an exponent check (below)
                        node.exp = readingExp ? stoi(whole) : 1;
                    } else {//if no X coeff is the whole and exp 0 for other function use
                        node.coeff = stoi(whole);
                        node.exp = 0;
                    }
                    if (negative) node.coeff *= -1;//makes extra sure the terms negative
                    equation[pos].insertitem(node);//inserts into linklist from array
                    cout << node.coeff << "X^" << node.exp << " ";//use to check
                    node = {0, 0, nullptr};//reset
                }
                negative = (read == '-'); //reset after !whole.empty
                whole = "";
                hasX = false;
                readingExp = false;
                continue;
            }

            if (read == '\n') { //covers a new line in a file
                if (!whole.empty() || hasX) {
                    if (hasX) {
                        node.exp = readingExp ? stoi(whole) : 1;
                    } else {
                        node.coeff = stoi(whole);
                        node.exp = 0;
                    }
                    if (negative) node.coeff *= -1;
                    equation[pos].insertitem(node);
                    cout << node.coeff << "X^" << node.exp << " ";
                }
                pos++; // position change for array and resents
                whole = "";
                node = {0, 0, nullptr};
                hasX = false;
                readingExp = false;
                negative = false;
                continue;
            }

            if (isdigit(read)) {//collects numbers and pushes in whole
                whole += read;
            }
            else if (read == 'X' || read == 'x') {// confirms X, loads coefficient, resets whole and leads into Exponent check
                node.coeff = whole.empty() ? 1 : stoi(whole);
                whole = "";
                hasX = true;
            }
            else if (read == '^') {
                readingExp = true;
                whole = "";
            }
        }

        if (!whole.empty() || hasX) {//checks for exponent again incase of last term that gets cut out
            if (hasX) {
                node.exp = readingExp ? stoi(whole) : 1;
            } else {
                node.coeff = stoi(whole);
                node.exp = 0;
            }
            if (negative) node.coeff *= -1;
            equation[pos].insertitem(node);
            cout << node.coeff << "X^" << node.exp << " ";
        }
    }

    // Method to output all the items in the linked list
    void printlist(ofstream &fout){
        nodetype *present = begin->next; //present pointer is the start of the list
        bool FirstTerm = true;

        while(present != NULL){//if not empty and contains a value run & checks all non first terms but does the else if first
            if(!FirstTerm) fout << (present->coeff >= 0 ? " + " : " - ");
            else if(present->coeff < 0) fout << " - ";
            FirstTerm = false;

            int abscoefficient = abs(present->coeff);//helps the plus and minus slide through well
            if (abscoefficient != 1 || present->exp == 0){//keeps 1's from being printed and keeps non present exponents out
                fout << abscoefficient;
            }
            if(present->exp > 0) fout << 'X';//checks for exponent greater than 0 so it knows if exponent is present
            if(present->exp > 1) fout << '^' << present->exp;

            present = present->next;//loades next term
        }
    }

    // Method to add two equations & compares to order
    equation add(equation e2){
        equation result;
        nodetype *P1 = this->begin->next;
        nodetype *P2 = e2.begin->next;

        while(P1 != NULL || P2 != NULL){
            nodetype temp;

            if(P1 == NULL){// loads P2 or P1 incase one is empty to finiah the terms
                temp.coeff = P2->coeff;
                temp.exp = P2->exp;
                P2 = P2->next;
            }else if(P2 == NULL){
                temp.coeff = P1->coeff;
                temp.exp = P1->exp;
                P1 = P1->next;
            }else if(P1->exp > P2->exp){ //goes to match exponents and plays a role in ordering the terms
                temp.coeff = P1->coeff;
                temp.exp = P1->exp;
                P1 = P1->next;
            }else if(P1->exp < P2->exp){
                temp.coeff = P2->coeff;
                temp.exp = P2->exp;
                P2 = P2->next;
            }else{  //if exponents match add the coefficients and then load the next one
                temp.coeff = P1->coeff + P2->coeff;
                temp.exp = P1->exp;
                P1 = P1->next;
                P2 = P2->next;
                if(temp.coeff == 0) continue; // skips 0
            }
            result.insertitem(temp);// loads the temp into insertitem list
        }
        return result;
    }
};

int main() { 
    ifstream fin("input.txt");
    ofstream fout("output.txt");
    equation equations[6];
    equation result;
//kinda explains itself with cout
    if (!fin.is_open() || !fout.is_open()){
        cout << "ERROR NOT OPENED" << endl;
    }
    for(int i = 0; i < 6; i ++){ //loads the equations with each line of the file
        equations[i].readval(fin, equations);
    }
//does the add comparision of every odd line to its even counterpart
    for(int i = 0; i < 6; i += 2){
        result = equations[i].add(equations[i + 1]);
        result.printlist(fout);
        fout << endl;
    }

    fin.close();
    fout.close();

    return 0;
}
