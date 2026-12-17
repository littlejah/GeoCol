//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Sample.h"
#include "BaseForm.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm4 *Form4;
//---------------------------------------------------------------------------
__fastcall TForm4::TForm4(TComponent* Owner)
        : TForm(Owner)
{
}
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
void __fastcall TForm4::CloseBtnClick(TObject *Sender)
{
Close();        
}
//---------------------------------------------------------------------------
void __fastcall TForm4::AddBtnClick(TObject *Sender)
{
TSample_Definition sample;
sample.from=StrToFloat(IntFrom->Text);
if(SampleType->ItemIndex==0)
{sample.to=StrToFloat(IntTo->Text);
}
else
{sample.to=sample.from;
}
sample.type=SampleType->ItemIndex;
Form1->Check();
if(sample.to>Form1->RiftDeep)
{MessageBoxA(Handle,"Глубина отбора больше глубины скважины","Ошибка",MB_OK);
 return;
}
Form1->SampleDefs.push_back(sample);
Form1->FillSampleGrid();
ClearForm();


}
//---------------------------------------------------------------------------
void TForm4::ClearForm()
{
IntFrom->Text="";
IntTo->Text="";
SampleType->ItemIndex=0;
}

void TForm4::FillForm(TSample_Definition &Sample,int Index)
{
curr_sample=Index;
IntFrom->Text=FloatToStr(Sample.from);
IntTo->Text=FloatToStr(Sample.to);
if (Sample.type==0)
 {IntTo->Visible=true;
 }
else
 {IntTo->Visible=false;}
SampleType->ItemIndex=Sample.type;
}

void __fastcall TForm4::OkBtnClick(TObject *Sender)
{
double dtemp;
dtemp=StrToFloat(IntFrom->Text);
Form1->Check();
if(dtemp>Form1->RiftDeep)
{MessageBoxA(Handle,"Глубина отбора больше глубины скважины","Ошибка",MB_OK);
 return;
}
if(SampleType->ItemIndex==0)
{
Form1->SampleDefs[curr_sample].from=StrToFloat(IntFrom->Text);
Form1->SampleDefs[curr_sample].to=StrToFloat(IntTo->Text);
Form1->SampleDefs[curr_sample].type=SampleType->ItemIndex;
}
else
{
Form1->SampleDefs[curr_sample].from=StrToFloat(IntFrom->Text);
Form1->SampleDefs[curr_sample].to=StrToFloat(IntFrom->Text);
Form1->SampleDefs[curr_sample].type=SampleType->ItemIndex;
}
Form1->FillSampleGrid();
}
//---------------------------------------------------------------------------
void __fastcall TForm4::SampleTypeClick(TObject *Sender)
{
if (SampleType->ItemIndex==1||SampleType->ItemIndex==2)
  {IntTo->Visible=false;
  }
else
  {IntTo->Visible=true;
  }
}
//---------------------------------------------------------------------------

