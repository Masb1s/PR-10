#ifndef Unit1H
#define Unit1H

#include <vcl.h>
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#pragma hdrstop

//---------------------------------------------------------

class Telement { public: virtual double rezult(double x = 0) = 0; virtual ~Telement() {} };

//---------------------------------------------------------

class Number : public Telement {
    double value;
public: Number(double v) : value(v) {}
    double rezult(double x = 0) override { return value; }
};

//---------------------------------------------------------

class Variable : public Telement {
public: double rezult(double x = 0) override { return x; }
};

//---------------------------------------------------------

class Plus : public Telement {
    Telement *left, *right;
public:
    Plus(Telement* l, Telement* r) : left(l), right(r) {}
    double rezult(double x = 0) override { return left->rezult(x) + right->rezult(x); }
    ~Plus() { delete left; delete right; }
};

//---------------------------------------------------------

class Minus : public Telement {
    Telement *left, *right;
public:
    Minus(Telement* l, Telement* r) : left(l), right(r) {}
    double rezult(double x = 0) override { return left->rezult(x) - right->rezult(x); }
    ~Minus() { delete left; delete right; }
};

//---------------------------------------------------------

class Mult : public Telement {
    Telement *left, *right;
public:
    Mult(Telement* l, Telement* r) : left(l), right(r) {}
    double rezult(double x = 0) override { return left->rezult(x) * right->rezult(x); }
    ~Mult() { delete left; delete right; }
};

//---------------------------------------------------------

class Div : public Telement {
    Telement *left, *right;
public:
    Div(Telement* l, Telement* r) : left(l), right(r) {}
    double rezult(double x = 0) override { return left->rezult(x) / right->rezult(x); }
    ~Div() { delete left; delete right; }
};

//---------------------------------------------------------

class PowOp : public Telement {
    Telement *left, *right;
public:
    PowOp(Telement* l, Telement* r) : left(l), right(r) {}
    double rezult(double x = 0) override { return pow(left->rezult(x), right->rezult(x)); }
    ~PowOp() { delete left; delete right; }
};

//---------------------------------------------------------

class SqrtOp : public Telement {
    Telement *arg;
public:
    SqrtOp(Telement* a) : arg(a) {}
    double rezult(double x = 0) override { return sqrt(arg->rezult(x)); }
    ~SqrtOp() { delete arg; }
};

//---------------------------------------------------------

Telement* parseExpression(const String &s, int &pos);
Telement* parseTerm(const String &s, int &pos);
Telement* parseFactor(const String &s, int &pos);
Telement* parseNumberOrVariable(const String &s, int &pos);
Telement* form(const String &expr);

//---------------------------------------------------------

class TForm1 : public TForm
{
__published:
    TEdit *Edit1;
    TEdit *Edit2;
    TEdit *Edit3;
    TEdit *Edit4;
    TComboBox *ComboBox1;
    TButton *Button1;
    TButton *Button2;
    TLabel *Label1;
    TLabel *Label2;

    void __fastcall Button1Click(TObject *Sender);
    void __fastcall Button2Click(TObject *Sender);
    void __fastcall ComboBox1Change(TObject *Sender);

public:
    __fastcall TForm1(TComponent* Owner);
};

extern PACKAGE TForm1 *Form1;

#endif
