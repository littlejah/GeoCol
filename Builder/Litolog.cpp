//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Litolog.h"
#include "Construct.h"
#include "BaseForm.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
void replace(AnsiString &Text,char delimiter)
{
for (unsigned int i=1;i<=Text.Length();i++)
{
if(Text[i]==delimiter)Text[i]='\n';
}

}

TForm2 *Form2;
//---------------------------------------------------------------------------
__fastcall TForm2::TForm2(TComponent* Owner)
        : TForm(Owner)
{
Grunt.SetFileName(Form1->AppDir+"Dic\\Grunt.dic");
Grunt.Load();
Grunt.FilStringList(GroundTypeCB->Items);
last_deep=0;
}
//---------------------------------------------------------------------------
void __fastcall TForm2::GroundTypeCBSelect(TObject *Sender)
{
grunt_selected=GroundTypeCB->ItemIndex;
Description->Lines->Clear();
Description->Lines->Add(Grunt.records[grunt_selected].value);
Form3->use=Grunt.records[GroundTypeCB->ItemIndex].UsingEnd;
}
//---------------------------------------------------------------------------
void __fastcall TForm2::ConstructBtnClick(TObject *Sender)
{
if(GroundTypeCB->ItemIndex==-1)return;
Form3->use=Grunt.records[GroundTypeCB->ItemIndex].UsingEnd;
Form3->Description->Lines=Form2->Description->Lines;
Form3->Show();
}
//---------------------------------------------------------------------------

void __fastcall TForm2::AddGruntDefButtClick(TObject *Sender)
{
try
{
AddGruntDef();
ClearForm();
Form1->Check();
Form1->FillLayerGrid();
Form1->FillStatZondGrid();
}
catch (const Exception &E)
{
return;

}

}
//---------------------------------------------------------------------------


void TForm2::AddGruntDef(void)
{
TGrunt_Definition grunt;
try
{
//grunt.layer_deep=StrToFloat(DeepBase->Text);
grunt.layer_amount=StrToFloat(LayerPower->Text);
grunt.Strat1=StratIdx1->Text;
grunt.Strat2=StratIdx2->Text;
grunt.Strat3=StratIdx3->Text;
if(GroundTypeCB->ItemIndex==-1)
    {Application->MessageBoxA("Форма заполнена не до конца","Ошибка",MB_OK);
     return;
    }
grunt.GruntIdx=GroundTypeCB->ItemIndex;
for (unsigned int i=0;i<Form1->association.size();i++)
 {if (grunt.GruntIdx==Form1->association[i].grunt_idx)
  {grunt.HatchName=Form1->association[i].hatch_name;
   grunt.HatchIdx=Form1->association[i].hatch_idx;
   grunt.hatch_angle=Form1->association[i].angle;
   grunt.hatch_scale=Form1->association[i].scale;
   break;
  }
  else
  {grunt.HatchName="SOLID";
   grunt.HatchIdx=0;
   grunt.hatch_angle=0;
   grunt.hatch_scale=1;
  }
 }
for(unsigned int i=0;i<Description->Lines->Count;i++)
  {grunt.Description->Add(Description->Lines->Strings[i]);}
Form1->GruntDefs.push_back(grunt);
last_deep=grunt.layer_deep;
}

catch (const Exception &E)
{
return;

}
}

void TForm2::ClearForm(void)
{
LayerPower->Text="";
DeepBase->Text="";
StratIdx1->Text="";
StratIdx2->Text="";
StratIdx3->Text="";
GroundTypeCB->ItemIndex=-1;
Description->Lines->Clear();
}


void TForm2::FillForm(TGrunt_Definition &GruntDef,int index)
{
curr_index=index;
LayerPower->Text=FloatToStr(GruntDef.layer_amount);
DeepBase->Text=FloatToStr(GruntDef.layer_deep);
StratIdx1->Text=GruntDef.Strat1;
StratIdx2->Text=GruntDef.Strat2;
StratIdx3->Text=GruntDef.Strat3;
GroundTypeCB->ItemIndex=GruntDef.GruntIdx;
Description->Lines=(TStrings*)GruntDef.Description;
}

void __fastcall TForm2::LayerPowerExit(TObject *Sender)
{
if(LayerPower->Text=="")return;
Form1->Check();
last_deep=Form1->RiftDeep+StrToFloat(LayerPower->Text);
DeepBase->Text=FloatToStr(last_deep);
}
//---------------------------------------------------------------------------

void __fastcall TForm2::CloseBTNClick(TObject *Sender)
{
Form1->FillLayerGrid();
Close();
}
//---------------------------------------------------------------------------
void __fastcall TForm2::OKClick(TObject *Sender)
{
//Form1->GruntDefs[curr_index].layer_deep=StrToFloat(DeepBase->Text);
Form1->GruntDefs[curr_index].layer_amount=StrToFloat(LayerPower->Text);
Form1->GruntDefs[curr_index].Strat1=StratIdx1->Text;
Form1->GruntDefs[curr_index].Strat2=StratIdx2->Text;
Form1->GruntDefs[curr_index].Strat3=StratIdx3->Text;
if(GroundTypeCB->ItemIndex==-1)
    {Application->MessageBoxA("Форма заполнена не до конца","Ошибка",MB_OK);
     return;
    }
Form1->GruntDefs[curr_index].GruntIdx=GroundTypeCB->ItemIndex;
for (unsigned int i=0;i<Form1->association.size();i++)
 {if (Form1->GruntDefs[curr_index].GruntIdx==Form1->association[i].grunt_idx)
  {Form1->GruntDefs[curr_index].HatchName=Form1->association[i].hatch_name;
   Form1->GruntDefs[curr_index].HatchIdx=Form1->association[i].hatch_idx;
   Form1->GruntDefs[curr_index].hatch_angle=Form1->association[i].angle;
   Form1->GruntDefs[curr_index].hatch_scale=Form1->association[i].scale;
   break;
  }
  else
  {Form1->GruntDefs[curr_index].HatchName="SOLID";
   Form1->GruntDefs[curr_index].HatchIdx=0;
   Form1->GruntDefs[curr_index].hatch_angle=0;
   Form1->GruntDefs[curr_index].hatch_scale=1;
  }
 }
 Form1->GruntDefs[curr_index].Description->Clear();
for(unsigned int i=0;i<Description->Lines->Count;i++)
  {Form1->GruntDefs[curr_index].Description->Add(Description->Lines->Strings[i]);}
//Form1->GruntDefs.push_back(grunt);
last_deep=Form1->GruntDefs[curr_index].layer_deep;
Form1->Check();
Form1->FillLayerGrid();
//Close();
}






//---------------------------------------------------------------------------

