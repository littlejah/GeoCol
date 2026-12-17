//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Construct.h"
#include "Litolog.h"
#include "BaseForm.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm3 *Form3;
//---------------------------------------------------------------------------
__fastcall TForm3::TForm3(TComponent* Owner)
        : TForm(Owner)
{
dicts[0].SetFileName(Form1->AppDir+"Dic\\Color.dic");
dicts[1].SetFileName(Form1->AppDir+"Dic\\Consist.dic");
dicts[2].SetFileName(Form1->AppDir+"Dic\\Obvodnenie.dic");
dicts[3].SetFileName(Form1->AppDir+"Dic\\Plotn.dic");
dicts[5].SetFileName(Form1->AppDir+"Dic\\Struct.dic");
dicts[4].SetFileName(Form1->AppDir+"Dic\\PROSLOY.dic");
dicts[6].SetFileName(Form1->AppDir+"Dic\\Vkluch.dic");
dicts[7].SetFileName(Form1->AppDir+"Dic\\Vtorich.dic");
dicts[8].SetFileName(Form1->AppDir+"Dic\\Zapolnitel.dic");
dicts[9].SetFileName(Form1->AppDir+"Dic\\Grunt.dic");
dicts[10].SetFileName(Form1->AppDir+"Dic\\Grunt.dic");
dicts[11].SetFileName(Form1->AppDir+"Dic\\Grunt.dic");
dicts[12].SetFileName(Form1->AppDir+"Dic\\Grunt.dic");
dicts[13].SetFileName(Form1->AppDir+"Dic\\Grunt.dic");
dicts[14].SetFileName(Form1->AppDir+"Dic\\Grunt.dic");
for(unsigned int i=0;i<15;i++)dicts[i].Load();
PropName->TabIndex=0;
dicts[0].FilStringList(Props->Items);
Curr_line=0;

}
//---------------------------------------------------------------------------

void __fastcall TForm3::Button1Click(TObject *Sender)
{
//adds=1;
Form2->Description->Lines=Form3->Description->Lines;
Close();
}
//---------------------------------------------------------------------------
void __fastcall TForm3::PropNameChange(TObject *Sender)
{
dicts[PropName->TabIndex].FilStringListEx(Props->Items,use);
}
//---------------------------------------------------------------------------
void __fastcall TForm3::FormShow(TObject *Sender)
{
 dicts[0].FilStringListEx(Props->Items,use);
}
//---------------------------------------------------------------------------
void __fastcall TForm3::PropsDblClick(TObject *Sender)
{
//AnsiString tl1,tl2;

Description->Lines->Text=Description->Lines->Text+" "+Props->Items->Strings[Props->ItemIndex];
//adds++;
//if(adds%6==0){Description->Lines->Add("");Curr_line++;}

//tl1=Description->Lines->Strings[Curr_line];
//tl2=Props->Items->Strings[Props->ItemIndex];
}
//---------------------------------------------------------------------------
void __fastcall TForm3::Button2Click(TObject *Sender)
{
Description->Lines->Text=Description->Lines->Text+", ";
}
//---------------------------------------------------------------------------

