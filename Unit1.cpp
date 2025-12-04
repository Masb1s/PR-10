#include <vcl.h>
#pragma hdrstop
#include "Unit1.h"
#include <math.h>

#pragma package(smart_init)
#pragma resource "*.dfm"

TForm1 *Form1;

//---------------------------------------------------------

__fastcall TForm1::TForm1(TComponent* Owner) : TForm(Owner)
{
    ComboBox1->Items->Add("4");
    ComboBox1->Items->Add("5");
    ComboBox1->Items->Add("6");
    ComboBox1->Items->Add("7");
    ComboBox1->Items->Add("8");
    ComboBox1->Text = "4";
}

//---------------------------------------------------------

Telement* parseNumberOrVariable(const String &s, int &pos)
{
    while(pos<=s.Length() && s[pos]==' ') pos++;
    if(pos<=s.Length() && s[pos]=='x'){ pos++; return new Variable(); }

    double v=0;
    while(pos<=s.Length() && s[pos]>='0' && s[pos]<='9'){ v=v*10+(s[pos]-'0'); pos++; }
    if(pos<=s.Length() && s[pos]=='.'){ pos++; double f=0.1;
        while(pos<=s.Length() && s[pos]>='0' && s[pos]<='9'){ v+=(s[pos]-'0')*f; f/=10; pos++; }
    }
    return new Number(v);
}

//---------------------------------------------------------

Telement* parseFactor(const String &s, int &pos)
{
    while(pos<=s.Length() && s[pos]==' ') pos++;

    if(pos<=s.Length() && s[pos]=='√'){ pos++; return new SqrtOp(parseFactor(s,pos)); }

    if(pos<=s.Length() && s.SubString(pos,5).LowerCase()=="sqrt("){
        pos+=5; Telement* r=parseExpression(s,pos); if(s[pos]==')') pos++; return new SqrtOp(r);
    }

    if(s[pos]=='('){ pos++; Telement* r=parseExpression(s,pos); if(s[pos]==')') pos++; return r; }

    return parseNumberOrVariable(s,pos);
}

//---------------------------------------------------------

Telement* parseTerm(const String &s, int &pos)
{
    Telement* L=parseFactor(s,pos);

    while(pos<=s.Length())
    {
        while(pos<=s.Length() && s[pos]==' ') pos++;
		if(pos>s.Length()) break;

        if(s[pos]=='^'){ pos++; L=new PowOp(L,parseFactor(s,pos)); }
        else if(s[pos]=='*'){ pos++; L=new Mult(L,parseFactor(s,pos)); }
        else if(s[pos]=='/'){ pos++; L=new Div(L,parseFactor(s,pos)); }
        else break;
    }
    return L;
}

//---------------------------------------------------------

Telement* parseExpression(const String &s, int &pos)
{
    Telement* L=parseTerm(s,pos);

    while(pos<=s.Length())
    {
        while(pos<=s.Length() && s[pos]==' ') pos++;
        if(s[pos]=='+'){ pos++; L=new Plus(L,parseTerm(s,pos)); }
        else if(s[pos]=='-'){ pos++; L=new Minus(L,parseTerm(s,pos)); }
        else break;
    }
    return L;
}

//---------------------------------------------------------

Telement* form(const String &expr)
{
    int p=1; return parseExpression(expr,p);
}

//---------------------------------------------------------

void __fastcall TForm1::Button1Click(TObject *Sender)
{
    int d=StrToInt(ComboBox1->Text);
    if(d<4)d=4; if(d>8)d=8;

    Telement *X=form(Edit1->Text);
    double x=X->rezult(); delete X;

    Edit3->Text = FloatToStrF(x,ffFixed,20,d);

    Telement *F=form(Edit2->Text);
    double fx=F->rezult(x); delete F;

    Edit4->Text = FloatToStrF(fx,ffFixed,20,d);
}

//---------------------------------------------------------

void __fastcall TForm1::Button2Click(TObject *Sender)  { Close(); }
void __fastcall TForm1::ComboBox1Change(TObject *Sender){ Button1Click(NULL); }

//---------------------------------------------------------

