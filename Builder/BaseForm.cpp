//---------------------------------------------------------------------------

#include <vcl.h>
#include <math.h>
#pragma hdrstop

#include "BaseForm.h"
#include "Sample.h"
#include <math.h>

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;
void replace(AnsiString &Text,char delimiter)
{
for (unsigned int i=1;i<=Text.Length();i++)
{
if(Text[i]==delimiter)Text[i]='\n';
if(Text[i]==0x09)Text[i]=' ';
}

}
//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
        : TForm(Owner)
{
DecimalSeparator='.';
AppDir=Application->ExeName;
int k;
for (k=AppDir.Length();k>=1;k--)
{
if(AppDir[k]=='\\')break;
}
AppDir=AppDir.Delete(k+1,AppDir.Length()-k);
PatFileName=AppDir+"Pat\\acadiso.pat";


//Application->MessageBoxA(AppDir.c_str(),AppDir.c_str(),MB_OK);
LoadPatterns();
for (unsigned int i=0;i<hatch_patterns.size();i++)
 {Hatch->Items->Add(hatch_patterns[i].name);
 }
Grunt_dic.SetFileName(AppDir+"Dic\\Grunt.dic");
Grunt_dic.Load();
Grunt_dic.FilStringList(Grunt->Items);
LoadAssociations();
SampleGrid->Cells[0][0]="N п/п";
SampleGrid->Cells[1][0]="От";
SampleGrid->Cells[2][0]="До";
SampleGrid->Cells[3][0]="Тип";
StatZondGrid->Cells[0][0]="Глубина";
StatZondGrid->Cells[1][0]="F, МПа";
StatZondGrid->Cells[2][0]="Q, Кн";
deep_step=0.5;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::AddLayerBtnClick(TObject *Sender)
{
Form2->ClearForm();
Form2->AddGruntDefButt->Visible=true;
Form2->CloseBTN->Visible=true;
Form2->OK->Visible=false;

Form2->Show();
}
//---------------------------------------------------------------------------

bool TForm1::LoadPatterns(void)
 {TStringList *PatFile=new TStringList();
  TStringList *TempSl=new TStringList();
  pattern_data pat_data;
  vector<float> dash;
  unsigned int i;
  bool first=true;
  AnsiString temp;
  PatFile->LoadFromFile(PatFileName);
  for (i=0;i<PatFile->Count;i++)
   {
   temp=PatFile->Strings[i];
  //  Application->MessageBox(PatFile->Strings[i].c_str(), "Look", MB_OK);
   if(PatFile->Strings[i]=="")continue;
   if(PatFile->Strings[i][1]==';')continue;
   if(PatFile->Strings[i][1]=='*')
       { if(first!=true)hatch_patterns.push_back(pat_data);
         pat_data.pat_lines.clear();
         temp=PatFile->Strings[i];
         replace(temp,'*'); replace(temp,',');
         TempSl->Text=temp;
         pat_data.name=TempSl->Strings[1];
         first=false;
         continue;
       }
   replace(temp,',');
   TempSl->Text=temp;
   dash.clear();
   for (unsigned int j=5;j<TempSl->Count;j++)
     {dash.push_back(StrToFloat(TempSl->Strings[j]));
     }
   pat_data.pat_lines.push_back(pattern_line(StrToFloat(TempSl->Strings[0]),vertex(StrToFloat(TempSl->Strings[1]),StrToFloat(TempSl->Strings[2])),vertex(StrToFloat(TempSl->Strings[3]),StrToFloat(TempSl->Strings[4])),dash));
   }




 }

void TForm1::VisualizeHatch(Graphics::TCanvas* Canvas,int hatch_idx)
{

if(hatch_idx==-1)return;
Canvas->Brush->Color=clWhite;
Canvas->FillRect(TRect(0,0,100,100));
for(unsigned int i=0;i<hatch_patterns[hatch_idx].pat_lines.size();i++)
 {
  VisualizeLine(Canvas,hatch_patterns[hatch_idx].pat_lines[i]) ;

 }

}

void TForm1::VisualizeLine(Graphics::TCanvas* Canvas,pattern_line &line)
{
double angle=line.angle*M_PI/180;
double x1,x2,y1,y2,offsetx,offsety;
double scale=2;
x1=line.basepoint.x;x2=x1;
y1=line.basepoint.y;y2=y1;
offsetx=line.offset.x;
offsety=line.offset.y;
double pat_len=0;
if(line.dash.size()==0)
 { for (unsigned int ctr=0;ctr<(int)(100/fabs(line.offset.y))+10;ctr++)
   {

    x1=line.basepoint.x+ctr*offsety*cos(M_PI_2+angle)+ctr*offsetx*cos(angle);
    y1=line.basepoint.y+ctr*offsety*sin(M_PI_2+angle)+ctr*offsetx*sin(angle);
    x2=x1+150*cos(angle);
    y2=y1+150*sin(angle);
    Canvas->MoveTo((int)(scale*x1),100-(int)scale*y1);
    Canvas->LineTo((int)(scale*x2),100-(int)(scale*y2));
    x2=x1-150*cos(angle);
    y2=y1-150*sin(angle);
    Canvas->MoveTo((int)(scale*x1),100-(int)scale*y1);
    Canvas->LineTo((int)(scale*x2),100-(int)(scale*y2));
    x1=line.basepoint.x-ctr*offsety*cos(M_PI_2+angle)-ctr*offsetx*cos(angle);
    y1=line.basepoint.y-ctr*offsety*sin(M_PI_2+angle)-ctr*offsetx*sin(angle);
    x2=x1+150*cos(angle);
    y2=y1+150*sin(angle);
    Canvas->MoveTo((int)scale*x1,100-(int)scale*y1);
    Canvas->LineTo((int)(scale*x2),100-(int)(scale*y2));
    x2=x1-150*cos(angle);
    y2=y1-150*sin(angle);
    Canvas->MoveTo((int)scale*x1,100-(int)scale*y1);
    Canvas->LineTo((int)(scale*x2),100-(int)(scale*y2));
   }
  }
  else
   for (unsigned int ctr=0;ctr<(int)(200/fabs(line.offset.y))+10;ctr++)
   {pat_len=0;
    for(unsigned int i =0;i<line.dash.size();i++)pat_len=pat_len+fabs(line.dash[i]);
    //++
    x1=line.basepoint.x+ctr*offsety*cos(M_PI_2+angle)+ctr*offsetx*cos(angle);
    y1=line.basepoint.y+ctr*offsety*sin(M_PI_2+angle)+ctr*offsetx*sin(angle);
    x2=x1;y2=y1;
    double ct=150/pat_len;
   // Canvas->MoveTo((int)(scale*x1),100-(int)scale*y1);
    for(int ctr1=0;ctr1<150/pat_len;ctr1++)
     {double ds=line.dash[ctr1%line.dash.size()];
      if(line.dash[ctr1%line.dash.size()]>=0)
         {Canvas->MoveTo((int)(scale*x2),100-(int)(scale*y2));
          x2=x2+line.dash[ctr1%line.dash.size()]*cos(angle);
          y2=y2+line.dash[ctr1%line.dash.size()]*sin(angle);
          Canvas->LineTo((int)(scale*x2),100-(int)(scale*y2));
         }
      if(line.dash[ctr1%line.dash.size()]<0)
         {x2=x2-line.dash[ctr1%line.dash.size()]*cos(angle);
          y2=y2-line.dash[ctr1%line.dash.size()]*sin(angle);
         // Canvas->MoveTo((int)(scale*x2),100-(int)(scale*y2));
         }
     }
    //+-
    x1=line.basepoint.x+ctr*offsety*cos(M_PI_2+angle)+ctr*offsetx*cos(angle);
    y1=line.basepoint.y+ctr*offsety*sin(M_PI_2+angle)+ctr*offsetx*sin(angle);
    x2=x1;y2=y1;
     for(int ctr1=0;ctr1<150/pat_len;ctr1++)
     {if(line.dash[abs(ctr1%line.dash.size()-line.dash.size()+1)]>=0)
         {Canvas->MoveTo((int)(scale*x2),100-(int)(scale*y2));
          x2=x2-line.dash[abs(ctr1%line.dash.size()-line.dash.size())+1]*cos(angle);
          y2=y2-line.dash[abs(ctr1%line.dash.size()-line.dash.size())+1]*sin(angle);
          Canvas->LineTo((int)(scale*x2),100-(int)(scale*y2));
         }
      if(line.dash[abs(ctr1%line.dash.size()-line.dash.size()+1)]<0)
         {x2=x2+line.dash[abs(ctr1%line.dash.size()-line.dash.size()+1)]*cos(angle);
          y2=y2+line.dash[abs(ctr1%line.dash.size()-line.dash.size()+1)]*sin(angle);
         }
     }
    //-+
  x1=line.basepoint.x-ctr*offsety*cos(M_PI_2+angle)-ctr*offsetx*cos(angle);
    y1=line.basepoint.y-ctr*offsety*sin(M_PI_2+angle)-ctr*offsetx*sin(angle);
    x2=x1;y2=y1;
   // Canvas->MoveTo((int)(scale*x1),100-(int)scale*y1);
    for(int ctr1=0;ctr1<150/pat_len;ctr1++)
     {if(line.dash[ctr1%line.dash.size()]>=0)
         {Canvas->MoveTo((int)(scale*x2),100-(int)(scale*y2));
          x2=x2+line.dash[ctr1%line.dash.size()]*cos(angle);
          y2=y2+line.dash[ctr1%line.dash.size()]*sin(angle);
          Canvas->LineTo((int)(scale*x2),100-(int)(scale*y2));
         }
      if(line.dash[ctr1%line.dash.size()]<0)
         {x2=x2-line.dash[ctr1%line.dash.size()]*cos(angle);
          y2=y2-line.dash[ctr1%line.dash.size()]*sin(angle);
         // Canvas->MoveTo((int)(scale*x2),100-(int)(scale*y2));
         }
     }
    //--
    x1=line.basepoint.x-ctr*offsety*cos(M_PI_2+angle)-ctr*offsetx*cos(angle);
    y1=line.basepoint.y-ctr*offsety*sin(M_PI_2+angle)-ctr*offsetx*sin(angle);
    x2=x1;y2=y1;
     for(int ctr1=0;ctr1<150/pat_len;ctr1++)
     {if(line.dash[abs(ctr1%line.dash.size()-line.dash.size()+1)]>=0)
         {Canvas->MoveTo((int)(scale*x2),100-(int)(scale*y2));
          x2=x2-line.dash[abs(ctr1%line.dash.size()-line.dash.size()+1)]*cos(angle);
          y2=y2-line.dash[abs(ctr1%line.dash.size()-line.dash.size()+1)]*sin(angle);
          Canvas->LineTo((int)(scale*x2),100-(int)(scale*y2));
         }
      if(line.dash[abs(ctr1%line.dash.size()-line.dash.size())+1]<0)
         {x2=x2+line.dash[abs(ctr1%line.dash.size()-line.dash.size()+1)]*cos(angle);
          y2=y2+line.dash[abs(ctr1%line.dash.size()-line.dash.size()+1)]*sin(angle);
         }
     }
   }


}
void __fastcall TForm1::HatchDblClick(TObject *Sender)
{

VisualizeHatch(HatchPreview->Canvas,Hatch->ItemIndex);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::AssocButtClick(TObject *Sender)
{

for (unsigned int i=0;i<association.size();i++)
 { if(association[i].grunt_idx==Grunt->ItemIndex&&Grunt->ItemIndex!=-1)
   {association[i].grunt_idx=Grunt->ItemIndex;
    association[i].grunt_name=Grunt->Items->Strings[Grunt->ItemIndex];
    association[i].hatch_idx=Hatch->ItemIndex;
    association[i].hatch_name=Hatch->Items->Strings[Hatch->ItemIndex];
     association[i].angle=StrToFloat(Angle->Text);
     association[i].scale=StrToFloat(Scale->Text);

    return;
    }
   }

    hatch_assoc assoc;
    assoc.grunt_idx=Grunt->ItemIndex;
    assoc.grunt_name=Grunt->Items->Strings[Grunt->ItemIndex];
    assoc.hatch_idx=Hatch->ItemIndex;
    assoc.hatch_name=Hatch->Items->Strings[Hatch->ItemIndex];
    assoc.angle=StrToFloat(Angle->Text);
    assoc.scale=StrToFloat(Scale->Text);
    association.push_back(assoc);



}
//---------------------------------------------------------------------------

void __fastcall TForm1::GruntClick(TObject *Sender)
{
for (unsigned int i=0;i<association.size();i++)
 {if(association[i].grunt_idx==Grunt->ItemIndex)
   {Hatch->ItemIndex=association[i].hatch_idx;
    VisualizeHatch(HatchPreview->Canvas,Hatch->ItemIndex);
    Angle->Text=FloatToStr(association[i].angle);
    Scale->Text=FloatToStr(association[i].scale);

    return;
   }

 }
}
//---------------------------------------------------------------------------


void __fastcall TForm1::Button1Click(TObject *Sender)
{
SaveAssociations();
}
//---------------------------------------------------------------------------
void TForm1::SaveAssociations(void)
{
TStringList *sl=new TStringList;
AnsiString temp;
for (unsigned int i=0;i<association.size();i++)
 {temp=IntToStr(association[i].grunt_idx)+"; "+association[i].grunt_name+"; "+IntToStr(association[i].hatch_idx)+"; "+association[i].hatch_name+"; "+FloatToStr(association[i].angle)+"; "+FloatToStr(association[i].scale)+";";
  sl->Add(temp);
  }
sl->SaveToFile(AppDir+"settings\\assoc.txt");
delete sl;

}

void TForm1::LoadAssociations(void)
{
TStringList *sl=new TStringList;
TStringList *tmp=new TStringList;
hatch_assoc assoc;
AnsiString temp;
sl->LoadFromFile(AppDir+"settings\\assoc.txt");
for(unsigned int i=0;i<sl->Count;i++)
 {temp=sl->Strings[i];
  replace(temp,';');
  tmp->Text=temp;
  assoc.grunt_idx=StrToInt(tmp->Strings[0]);
  assoc.grunt_name=tmp->Strings[1];
  assoc.hatch_idx=StrToInt(tmp->Strings[2]);
  assoc.hatch_name=tmp->Strings[3];
  assoc.angle=StrToFloat(tmp->Strings[4]);
  assoc.scale=StrToFloat(tmp->Strings[5]);
  association.push_back(assoc);

 }



}
void TForm1::FillLayerGrid()
{
LayerGrid->RowCount=GruntDefs.size()+1;
LayerGrid->Cells[0][0]="N п/п";
LayerGrid->Cells[1][0]="Мощьность";
LayerGrid->Cells[2][0]="Глубина";
LayerGrid->Cells[3][0]="Возраст";
LayerGrid->Cells[4][0]="Грунт";
LayerGrid->Cells[5][0]="Описание";
for(unsigned int i=0;i<GruntDefs.size();i++)
{
LayerGrid->Cells[0][i+1]=i+1;
LayerGrid->Cells[1][i+1]=FloatToStr(GruntDefs[i].layer_amount);
LayerGrid->Cells[2][i+1]=FloatToStr(GruntDefs[i].layer_deep);
LayerGrid->Cells[3][i+1]=GruntDefs[i].Strat1+GruntDefs[i].Strat2+GruntDefs[i].Strat3;
LayerGrid->Cells[4][i+1]=Grunt_dic.records[GruntDefs[i].GruntIdx].value;
LayerGrid->Cells[5][i+1]=GruntDefs[i].Description->Text;

}


}
void __fastcall TForm1::LayerEditBTNClick(TObject *Sender)
{

Form2->FillForm(GruntDefs[LayerGrid->Row-1],LayerGrid->Row-1);
Form2->OK->Visible=true;
 Form2->AddGruntDefButt->Visible=false;
Form2->CloseBTN->Visible=false;

Form2->Show();

}
//---------------------------------------------------------------------------

void __fastcall TForm1::AddSampleBtnClick(TObject *Sender)
{
Form4->AddBtn->Visible=true;
Form4->OkBtn->Visible=false;
Form4->Show();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::SampleEditBtnClick(TObject *Sender)
{
Form4->AddBtn->Visible=false;
Form4->OkBtn->Visible=true;
Form4->FillForm(SampleDefs[SampleGrid->Row-1],SampleGrid->Row-1);
Form4->Show();
}
//---------------------------------------------------------------------------


void TForm1::FillSampleGrid()
{
SampleGrid->RowCount=SampleDefs.size()+1;
SampleGrid->Cells[0][0]="N п/п";
SampleGrid->Cells[1][0]="От";
SampleGrid->Cells[2][0]="До";
SampleGrid->Cells[3][0]="Тип";

for(unsigned int i=0;i<SampleDefs.size();i++)
{
SampleGrid->Cells[0][i+1]=i+1;
SampleGrid->Cells[1][i+1]=FloatToStr(SampleDefs[i].from);
SampleGrid->Cells[2][i+1]=FloatToStr(SampleDefs[i].to);
if(SampleDefs[i].type==0)SampleGrid->Cells[3][i+1]="Монолит";
if(SampleDefs[i].type==1)SampleGrid->Cells[3][i+1]="Нарушенная";
if(SampleDefs[i].type==2)SampleGrid->Cells[3][i+1]="Отбор воды";

}
}


void TForm1::GetRiftAttribs(void)
{
RiftNumber=Number->Text;
if(Altitude->Text!="")RiftAltitude=StrToFloat(Altitude->Text);
else RiftAltitude=-100;

RiftDate=Date->Text;

if(Deep->Text!="")RiftDeep=StrToFloat(Deep->Text);
else RiftDeep=-100;
RiftScale=StrToFloat(ColumnScale->Text);
if(WaterAppear->Text!="")RiftWaterAppeared=StrToFloat(WaterAppear->Text);
else RiftWaterAppeared=-100;
RiftDataAppear=DataAppear->Text;
if(WaterStand->Text!="")RiftWaterStanded=StrToFloat(WaterStand->Text);
else RiftWaterStanded=-100;
RiftDataStand=DataStand->Text;
RiftChecker=Checker->Text;
RiftMaker=Maker->Text;
}

void TForm1::SetRiftAttribs(void)
{
Number->Text=RiftNumber;
if(RiftAltitude!=-100)Altitude->Text=FloatToStr(RiftAltitude);
else Altitude->Text="";
Date->Text=RiftDate;
if(RiftDeep!=-100)Deep->Text=FloatToStr(RiftDeep);
else  Deep->Text="";
ColumnScale->Text=FloatToStr(RiftScale);
if(RiftWaterAppeared!=-100)WaterAppear->Text=FloatToStr(RiftWaterAppeared);
else WaterAppear->Text="";
if(RiftWaterStanded!=-100)WaterStand->Text=FloatToStr(RiftWaterStanded);
else WaterStand->Text="";
Checker->Text=RiftChecker;
Maker->Text=RiftMaker;
DataStand->Text=RiftDataStand;
DataAppear->Text=RiftDataAppear;
}
void __fastcall TForm1::SaveBtnClick(TObject *Sender)
{
GetRiftAttribs();
if(SaveDialog1->Execute())
{
SaveData(SaveDialog1->FileName);
SaveDataOld(SaveDialog1->FileName);
};
}
//---------------------------------------------------------------------------
bool TForm1::SaveData(AnsiString FileName)
{
TStringList *file = new TStringList;
AnsiString temp;
file->Clear();
file->Add("Номер ="+RiftNumber);
file->Add("Абсолютная отмека ="+FloatToStr(RiftAltitude));
file->Add("Дата проходки ="+RiftDate);
file->Add("Глубина ="+FloatToStr(RiftDeep));
file->Add("Масштаб 1:X ="+FloatToStr(RiftScale));
file->Add("Вода появившаяся ="+FloatToStr(RiftWaterAppeared)+" = "+RiftDataAppear) ;
file->Add("Вода установившаяся ="+FloatToStr(RiftWaterStanded)+" = "+RiftDataStand);
file->Add("Составил ="+RiftMaker);
file->Add("Проверил ="+RiftChecker);
file->Add("Число слоев ="+IntToStr(GruntDefs.size()));
for(unsigned int i=0;i<GruntDefs.size();i++)
{temp="";
 temp=temp+";"+FloatToStr(GruntDefs[i].layer_deep);
 temp=temp+";"+FloatToStr(GruntDefs[i].layer_amount);
 temp=temp+";"+GruntDefs[i].Strat1;
 temp=temp+";"+GruntDefs[i].Strat2;
 temp=temp+";"+GruntDefs[i].Strat3;
 temp=temp+";"+GruntDefs[i].HatchName;
 temp=temp+";"+IntToStr(GruntDefs[i].HatchIdx);
 temp=temp+";"+FloatToStr(GruntDefs[i].hatch_angle);
 temp=temp+";"+FloatToStr(GruntDefs[i].hatch_scale);
 temp=temp+";"+IntToStr(GruntDefs[i].GruntIdx);
 for(unsigned int j=0;j<GruntDefs[i].Description->Count;j++)
 temp=temp+";"+GruntDefs[i].Description->Strings[j];
 file->Add(temp);
}
file->Add("Число отборов ="+IntToStr(SampleDefs.size()));
for(unsigned int i=0;i<SampleDefs.size();i++)
{
temp="";
temp=temp+";"+FloatToStr(SampleDefs[i].from);
temp=temp+";"+FloatToStr(SampleDefs[i].to);
temp=temp+";"+IntToStr(SampleDefs[i].type);
file->Add(temp);
}
file->SaveToFile(FileName);
delete file;
return true;

}
void __fastcall TForm1::LoadBtnClick(TObject *Sender)
{
if(OpenDialog1->Execute())
   {LoadData(OpenDialog1->FileName);
    SetRiftAttribs();
    FillLayerGrid();
    FillSampleGrid();
    FillStatZondGrid();


   }
}
bool TForm1::SaveDataOld(AnsiString FileName)
{
TStringList *file = new TStringList;
AnsiString temp;
file->Clear();
char buff[10];

file->Add("[GEOCOL 1.00]");
file->Add("");
file->Add("[свойства]");
file->Add("номер                       = \""+RiftNumber+"\"");
sprintf(buff,"%0.2f",RiftAltitude);
file->Add("отметка устья               = "+AnsiString(buff));
file->Add("дата                        = \""+RiftDate+"\"");
sprintf(buff,"%0.2f",RiftDeep);
file->Add("глубина                     = "+AnsiString(buff));
sprintf(buff,"%0.1f",RiftScale/100);
file->Add("масштаб                     = "+AnsiString(buff));
file->Add("составил                    = \""+RiftMaker+"\"");
file->Add("составил                    = \""+RiftChecker+"\"");
sprintf(buff,"%0.2f",RiftWaterAppeared);
file->Add("отм. воды (появившаяся)     = "+AnsiString(buff));
sprintf(buff,"%0.2f",RiftWaterStanded);
file->Add("отм. воды (установившаяся)  = "+AnsiString(buff));
file->Add("");
file->Add("[слои]");
for(unsigned int i=0;i<20;i++)
{
if(i<GruntDefs.size())
 {
file->Add("    <слой"+AnsiString(i+1)+">");
file->Add("        активен                            = 1");
file->Add("        гео. индекс                        = \""+GruntDefs[i].Strat1+GruntDefs[i].Strat2+GruntDefs[i].Strat1+"\"");
sprintf(buff,"%0.2f",GruntDefs[i].layer_amount);
file->Add("        мощность слоя                      = "+AnsiString(buff));
temp="";
for(unsigned int ctr=0;ctr<GruntDefs[i].Description->Count;ctr++)temp=temp+GruntDefs[i].Description->Strings[ctr];
file->Add("        наим. и хар. пород                 = \""+temp+"\"");
 }
else
 {
file->Add("    <слой"+AnsiString(i+1)+">");
file->Add("        активен                            = 0");
file->Add("        гео. индекс                        = \"\"");
file->Add("        мощность слоя                      = 0.0");
file->Add("        наим. и хар. пород                 = \"\"");
 }

}
file->Add("");
file->Add("[отборы]");
for(unsigned int i=0;i<20;i++)
{
if(i<SampleDefs.size())
 {
file->Add("    <отбор"+AnsiString(i+1)+">");
file->Add("        активен                            = 1");
sprintf(buff,"%0.2f",SampleDefs[i].from);
file->Add("        глубина от                         = "+AnsiString(buff));
sprintf(buff,"%0.2f",SampleDefs[i].to);
file->Add("        глубина до                         = "+AnsiString(buff));
file->Add("        тип отбора                         = "+AnsiString(SampleDefs[i].type));

 }
else
 {
file->Add("    <отбор"+AnsiString(i+1)+">");
file->Add("        активен                            = 0");
file->Add("        глубина от                         = 0.0");
file->Add("        глубина до                         = 0.0");
file->Add("        тип отбора                         = 0");
 }

}


file->SaveToFile(FileName+".txt");
}

//---------------------------------------------------------------------------
bool TForm1::LoadData(AnsiString FileName)
{
TStringList *file=new TStringList;
TStringList *tmp=new TStringList;
AnsiString temp;

int idx=9,itemp;
file->LoadFromFile(FileName);
temp=file->Strings[0];replace(temp,'=');tmp->Text=temp;
if(tmp->Count>=2)RiftNumber=tmp->Strings[1].Trim();
else RiftNumber="";

temp=file->Strings[1];replace(temp,'=');tmp->Text=temp;
if(tmp->Count>=2)RiftAltitude=StrToFloat(tmp->Strings[1]);
else RiftAltitude=-100;
temp=file->Strings[2];replace(temp,'=');tmp->Text=temp;
if(tmp->Count>=2)RiftDate=tmp->Strings[1].Trim();
else RiftDate="";
temp=file->Strings[3];replace(temp,'=');tmp->Text=temp;
if(tmp->Count>=2)RiftDeep=StrToFloat(tmp->Strings[1]);
else RiftDeep=0;
temp=file->Strings[4];replace(temp,'=');tmp->Text=temp;
if(tmp->Count>=2)RiftScale=StrToFloat(tmp->Strings[1]);
else RiftScale=100;

temp=file->Strings[5];replace(temp,'=');tmp->Text=temp;
if(tmp->Count==3){RiftWaterAppeared=StrToFloat(tmp->Strings[1]);RiftDataAppear=tmp->Strings[2].Trim();}
if(tmp->Count==2){RiftWaterAppeared=StrToFloat(tmp->Strings[1]);RiftDataAppear="";}
if(tmp->Count<2){RiftWaterAppeared=-100;RiftDataAppear="";}

temp=file->Strings[6];replace(temp,'=');tmp->Text=temp;
if(tmp->Count==3){RiftWaterStanded=StrToFloat(tmp->Strings[1]);RiftDataStand=tmp->Strings[2].Trim();}
if(tmp->Count==2){RiftWaterStanded=StrToFloat(tmp->Strings[1]);RiftDataStand="";}
if(tmp->Count<2){RiftWaterStanded=-100;RiftDataStand="";}


temp=file->Strings[7];replace(temp,'=');tmp->Text=temp;
if(tmp->Count>=2)RiftMaker=tmp->Strings[1].Trim();
else RiftMaker="";
temp=file->Strings[8];replace(temp,'=');tmp->Text=temp;
if(tmp->Count>=2)RiftChecker=tmp->Strings[1].Trim();
else RiftChecker="";
temp=file->Strings[9];replace(temp,'=');tmp->Text=temp;
idx=StrToInt(tmp->Strings[1]);
GruntDefs.clear();
for(unsigned int i=10;i<10+idx;i++)
{ TGrunt_Definition TempGrunt;
  temp=file->Strings[i];replace(temp,';');
  tmp->Text=temp;
  TempGrunt.layer_deep=StrToFloat(tmp->Strings[1]);
  TempGrunt.layer_amount=StrToFloat(tmp->Strings[2]);
  TempGrunt.Strat1=tmp->Strings[3];
  TempGrunt.Strat2=tmp->Strings[4];
  TempGrunt.Strat3=tmp->Strings[5];
  TempGrunt.HatchName=tmp->Strings[6];
  TempGrunt.HatchIdx=StrToInt(tmp->Strings[7]);
  TempGrunt.hatch_angle=StrToFloat(tmp->Strings[8]);
  TempGrunt.hatch_scale=StrToFloat(tmp->Strings[9]);
  TempGrunt.GruntIdx=StrToInt(tmp->Strings[10]);
  TempGrunt.Description->Clear();
  for(unsigned int j=11;j<tmp->Count;j++)
   { TempGrunt.Description->Add(tmp->Strings[j]);

   }
  GruntDefs.push_back(TempGrunt);
}
itemp=10+idx;
temp=file->Strings[itemp];replace(temp,'=');tmp->Text=temp;
idx=StrToInt(tmp->Strings[1]);
SampleDefs.clear();
for (unsigned int i=itemp+1;i<itemp+1+idx;i++)
{
TSample_Definition TempSample;
temp=file->Strings[i];replace(temp,';');tmp->Text=temp;
TempSample.from=StrToFloat(tmp->Strings[1]);
TempSample.to=StrToFloat(tmp->Strings[2]);
TempSample.type=StrToInt(tmp->Strings[3]);
SampleDefs.push_back(TempSample);
}
Check();

delete file;
delete tmp;



}

void TForm1::Check(void)
{
double last_deep=0;
for(unsigned int i=0;i<GruntDefs.size();i++)
{
last_deep=last_deep+GruntDefs[i].layer_amount;
GruntDefs[i].layer_deep=last_deep;
for(unsigned int j=0;j<association.size();j++)
 {if(GruntDefs[i].GruntIdx==association[j].grunt_idx)
   { GruntDefs[i].HatchName=association[j].hatch_name;
     GruntDefs[i].HatchIdx=association[j].hatch_idx;
     GruntDefs[i].hatch_angle=association[j].angle;
     GruntDefs[i].hatch_scale=association[j].scale;
   }
 }
}
RiftDeep=last_deep;

}

void __fastcall TForm1::MakeDxfBtnClick(TObject *Sender)
{
GetRiftAttribs();
Check();
SetRiftAttribs();
if(SaveDialog2->Execute())
 {DxfWrite(SaveDialog2->FileName);
 }
ShellExecute(Form1->Handle,"open",SaveDialog2->FileName.c_str(),NULL,NULL,SW_SHOW);

}
//---------------------------------------------------------------------------



bool TForm1::DxfWrite(AnsiString FileName)
{
R14DXF dxf;
  dxf.CreateDefault();
 vector<float> pt;pt.push_back(1);pt.push_back(-1);
 dxf.AddLTYPETableRecord("DASH_","- - -",64,pt);
 dxf.AddLAYERtableRecord("COL","ByLayer",3,0.2,0);
 dxf.AddSTYLEtableRecord("STANDART",64,2,0.9,10,0,2,"TXT","");
 DrawHeader(dxf);
 DrawLitology(dxf);
 DrawGrid(dxf);
 DrawDescription(dxf);
 DrawSamples(dxf);
 DrawWater(dxf);
 DrawDimLine(dxf);
 dxf.Write(FileName);



}

void TForm1::DrawHeader(R14DXF &dxf)
{
double vscale=RiftScale/1000.0f;
LINE line(vertex(0,0),vertex(0,0));
line.params.layer_name="0";
line.params.color=0;
line.Set(0,0,175,0);dxf.Add(line);
line.Set(0,48,175,48);dxf.Add(line);
line.Set(0,0,0,48);dxf.Add(line);
line.Set(8,0,8,48);dxf.Add(line);
line.Set(18,0,18,48);dxf.Add(line);
line.Set(28,0,28,48);dxf.Add(line);
line.Set(38,0,38,48);dxf.Add(line);
line.Set(50,0,50,48);dxf.Add(line);
line.Set(68,0,68,48);dxf.Add(line);
line.Set(138,0,138,48);dxf.Add(line);
line.Set(150,0,150,27);dxf.Add(line);
line.Set(162,0,162,48);dxf.Add(line);
line.Set(138,27,162,27);dxf.Add(line);
line.Set(175,0,175,48);dxf.Add(line);
STEXT text(vertex(0,0),"Угол1","STANDART",GA_CENTER,VA_MIDDLE,15,10,2,"",0);
text.params.set(line.params);
text.rotation_angle=90;
text.Set(13,24,"Стратиграф. индекс");dxf.Add(text);
text.Set(23,24,"Глубина подошвы слоя");dxf.Add(text);
text.Set(34,24,"Мощность слоя");dxf.Add(text);
text.Set(44,24,"Отметка подошвы слоя");dxf.Add(text);
text.Set(57,24,"Геолого-литологическая");dxf.Add(text);
text.Set(61,24,"колонка");dxf.Add(text);
text.Set(144,13.5,"Появление");dxf.Add(text);
text.Set(156,13.5,"Установление");dxf.Add(text);
text.Set(168.5,24,"Интервал отбора проб.");dxf.Add(text);
text.rotation_angle=0;
text.Set(150,37.5,"Уровень вод");dxf.Add(text);
text.Set(103,26,"Геолого-литологическое");dxf.Add(text);
text.Set(103,22,"описание грунтов");dxf.Add(text);
text.Set(87.5,56,"Cкв.N "+RiftNumber.Trim());dxf.Add(text);
text.galign=GA_LEFT;text.valign=VA_BASELINE;
text.Set(4,49,"Отметка устья скв.");dxf.Add(text);
char buff[10];
sprintf(buff,"%0.2f",RiftAltitude);
text.Set(44,49,buff);dxf.Add(text);
text.Set(90,49,"дата проходки:   "+RiftDate.Trim());dxf.Add(text);
text.galign=GA_LEFT;text.valign=VA_BASELINE;
text.Set(4,-RiftDeep/vscale-7,"Составил: "+RiftMaker.Trim());dxf.Add(text);
text.galign=GA_RIGHT;text.valign=VA_BASELINE;
text.Set(171,-RiftDeep/vscale-7,"Проверил: "+RiftChecker.Trim());dxf.Add(text);
}

void TForm1::DrawLitology(R14DXF &dxf)
{
double vscale=RiftScale/1000.0f;
double deep1,deep2;
LWPOLYLINE polyline;
HATCH hatch;

polyline.params.layer_name="0";
polyline.params.color=0;
polyline.flags=1;
polyline.constant_width=0;
hatch.params.set(polyline.params);
hatch.params.line_weight=20;
for(unsigned int i=0;i<GruntDefs.size();i++)
{

polyline.AddVertex(50,-(GruntDefs[i].layer_deep-GruntDefs[i].layer_amount)/vscale,0,0,0);
polyline.AddVertex(68,-(GruntDefs[i].layer_deep-GruntDefs[i].layer_amount)/vscale,0,0,0);
polyline.AddVertex(68,-GruntDefs[i].layer_deep/vscale,0,0,0);
polyline.AddVertex(50,-GruntDefs[i].layer_deep/vscale,0,0,0);
dxf.Add(polyline);
hatch.AddBoundaryPath(polyline,BP_POLYLINE|BP_EXTERNAL);
polyline.Clear();
polyline.AddVertex(58,-(GruntDefs[i].layer_deep-GruntDefs[i].layer_amount)/vscale,0,0,0);
polyline.AddVertex(60,-(GruntDefs[i].layer_deep-GruntDefs[i].layer_amount)/vscale,0,0,0);
polyline.AddVertex(60,-GruntDefs[i].layer_deep/vscale,0,0,0);
polyline.AddVertex(58,-GruntDefs[i].layer_deep/vscale,0,0,0);
dxf.Add(polyline);
hatch.AddBoundaryPath(polyline,BP_POLYLINE|BP_OUTERMOST);
hatch.pattern.name=GruntDefs[i].HatchName;
hatch.pattern_angle=GruntDefs[i].hatch_angle;
hatch.pattern_scale=GruntDefs[i].hatch_scale;
hatch.SetPatternData(hatch_patterns[GruntDefs[i].HatchIdx]);
dxf.Add(hatch);
hatch.boundaries.Clear();
polyline.Clear();

}

}

void TForm1::DrawGrid(R14DXF &dxf)
{
LINE line(vertex(0,0),vertex(0,0));
line.params.layer_name="0";
line.params.color=0;
STEXT text(vertex(0,0),"Угол1","STANDART",GA_CENTER,VA_MIDDLE,15,10,2,"",0);
text.params.set(line.params);
double vscale=RiftScale/1000.0f;
line.Set(0,0,0,-RiftDeep/vscale);dxf.Add(line);
line.Set(8,0,8,-RiftDeep/vscale);dxf.Add(line);
line.Set(18,0,18,-RiftDeep/vscale);dxf.Add(line);
line.Set(28,0,28,-RiftDeep/vscale);dxf.Add(line);
line.Set(38,0,38,-RiftDeep/vscale);dxf.Add(line);
line.Set(50,0,50,-RiftDeep/vscale);dxf.Add(line);
line.Set(68,0,68,-RiftDeep/vscale);dxf.Add(line);
line.Set(138,0,138,-RiftDeep/vscale);dxf.Add(line);
line.Set(150,0,150,-RiftDeep/vscale);dxf.Add(line);
line.Set(162,0,162,-RiftDeep/vscale);dxf.Add(line);
line.Set(175,0,175,-RiftDeep/vscale);dxf.Add(line);
line.Set(0,-RiftDeep/vscale,175,-RiftDeep/vscale);dxf.Add(line);
double text_size=2,index_size=1.6;
double strat_len1,strat_len2,strat_len3,text_height,row_heihgt;
text_height=text_size+index_size/2;
for (unsigned int i=0;i<GruntDefs.size();i++)
{ row_heihgt=GruntDefs[i].layer_amount/vscale;
 if(text_height<row_heihgt)
   {line.Set(8,-GruntDefs[i].layer_deep/vscale,50,-GruntDefs[i].layer_deep/vscale);dxf.Add(line);
    strat_len1=GruntDefs[i].Strat1.Length()*text_size;
    strat_len3=GruntDefs[i].Strat3.Length()*text_size;
    strat_len2=GruntDefs[i].Strat2.Length()*index_size;
    if(row_heihgt<(strat_len1+strat_len2+strat_len2))
     {text.rotation_angle=0;
      text.heigth=text_size;
      text.Set(13-(strat_len1+strat_len2)/2+text.heigth*sin(M_PI*text.obligue_angle/180),-(GruntDefs[i].layer_deep-GruntDefs[i].layer_amount/2)/vscale,GruntDefs[i].Strat1);dxf.Add(text);
      text.Set(13+(strat_len1+strat_len2)/2+text.heigth*sin(M_PI*text.obligue_angle/180),-(GruntDefs[i].layer_deep-GruntDefs[i].layer_amount/2)/vscale,GruntDefs[i].Strat3);dxf.Add(text);
      text.heigth=index_size;
      text.Set(13,-(GruntDefs[i].layer_deep-GruntDefs[i].layer_amount/2)/vscale-index_size/2,GruntDefs[i].Strat2);dxf.Add(text);
     }
    else
    { text.rotation_angle=90;
      text.heigth=text_size;
      text.Set(13,-(GruntDefs[i].layer_deep-GruntDefs[i].layer_amount/2)/vscale-(strat_len1+strat_len2)/2-text.heigth*sin(M_PI*text.obligue_angle/180),GruntDefs[i].Strat1);dxf.Add(text);
      text.Set(13,-(GruntDefs[i].layer_deep-GruntDefs[i].layer_amount/2)/vscale+(strat_len3+strat_len2)/2-text.heigth*sin(M_PI*text.obligue_angle/180),GruntDefs[i].Strat3);dxf.Add(text);
      text.heigth=index_size;
      text.Set(13+index_size/2,-(GruntDefs[i].layer_deep-GruntDefs[i].layer_amount/2)/vscale-text.heigth*sin(M_PI*text.obligue_angle/180),GruntDefs[i].Strat2);dxf.Add(text);
     }
   text.heigth=2;
   text.rotation_angle=0;
   char buff[10];

   sprintf(buff,"%0.1f",GruntDefs[i].layer_deep);
   text.Set(23,-GruntDefs[i].layer_deep/vscale+text.heigth/2+0.1,buff);dxf.Add(text);
   sprintf(buff,"%0.1f",GruntDefs[i].layer_amount);
   text.Set(33,-GruntDefs[i].layer_deep/vscale+text.heigth/2+0.1,buff);dxf.Add(text);
   sprintf(buff,"%0.2f",RiftAltitude-GruntDefs[i].layer_deep);
   text.Set(44,-GruntDefs[i].layer_deep/vscale+text.heigth/2+0.1,buff);dxf.Add(text);

   }
   else
   {

      double dp;
      strat_len1=GruntDefs[i].Strat1.Length()*text_size;
      strat_len3=GruntDefs[i].Strat3.Length()*text_size;
      strat_len2=GruntDefs[i].Strat2.Length()*index_size;
      text.heigth=2;
      text.rotation_angle=0;
      char buff[10];
      text.rotation_angle=0;
      text.heigth=text_size;
      dp=(GruntDefs[i].layer_deep-GruntDefs[i].layer_amount)/vscale+text_height;
      text.Set(13-(strat_len1+strat_len2)/2+text.heigth*sin(M_PI*text.obligue_angle/180),-dp+text_height/2,GruntDefs[i].Strat1);dxf.Add(text);
      text.Set(13+(strat_len3+strat_len2)/2+text.heigth*sin(M_PI*text.obligue_angle/180),-dp+text_height/2,GruntDefs[i].Strat3);dxf.Add(text);
      text.heigth=index_size;
      text.Set(13,-dp+text_height/2-index_size/2,GruntDefs[i].Strat2);dxf.Add(text);



    text.heigth=2;
   sprintf(buff,"%0.1f",GruntDefs[i].layer_deep);
   text.Set(23,-dp+text_height/2+0.1,buff);dxf.Add(text);
   sprintf(buff,"%0.1f",GruntDefs[i].layer_amount);
   text.Set(33,-dp+text_height/2+0.1,buff);dxf.Add(text);
   sprintf(buff,"%0.2f",RiftAltitude-GruntDefs[i].layer_deep);
   text.Set(44,-dp+text_height/2+0.1,buff);dxf.Add(text);
   line.Set(49,-dp,50,-GruntDefs[i].layer_deep/vscale);dxf.Add(line);
   line.Set(8,-dp,49,-dp);dxf.Add(line);
   }
}


}


void TForm1::DrawDescription(R14DXF &dxf)
{
LINE line(vertex(0,0),vertex(0,0));
line.params.layer_name="0";
line.params.color=0;
STEXT text(vertex(0,0),"Угол1","STANDART",GA_LEFT,VA_BASELINE,0,10,1.5,"",0);
text.params.set(line.params);
MTEXT mtext;
mtext.params.set(line.params);
mtext.text_height=1.5;
mtext.rect_width=68;



double vscale=RiftScale/1000.0f;
double desc_h,ldeep;
bool use_last=false;
for(unsigned int i=0;i<GruntDefs.size();i++)
{
desc_h=GruntDefs[i].Description->Count*mtext.text_height*mtext.line_spasing_factor;
if(desc_h<=GruntDefs[i].layer_amount/vscale)
 {
  if(use_last==false)
   {mtext.ClearLines();
  for(unsigned int j=0;j<GruntDefs[i].Description->Count;j++)
   {mtext.AddLine(GruntDefs[i].Description->Strings[j]);

    //text.Set(70,-(GruntDefs[i].layer_deep-GruntDefs[i].layer_amount)/vscale-text.heigth*(j+1)-1,GruntDefs[i].Description->Strings[j]);dxf.Add(text);

    }
   mtext.Set(70,-(GruntDefs[i].layer_deep-GruntDefs[i].layer_amount)/vscale-1);dxf.Add(mtext);
   line.Set(68,-GruntDefs[i].layer_deep/vscale,138,-GruntDefs[i].layer_deep/vscale);dxf.Add(line);
   }
  else
   {mtext.ClearLines();
    for(unsigned int j=0;j<GruntDefs[i].Description->Count;j++)
   {mtext.AddLine(GruntDefs[i].Description->Strings[j]);
    //text.Set(70,-ldeep-text.heigth*(j+2)-0.1,GruntDefs[i].Description->Strings[j]);dxf.Add(text);

    }
   mtext.Set(70,-ldeep-0.2);dxf.Add(mtext);
   line.Set(68,-GruntDefs[i].layer_deep/vscale,138,-GruntDefs[i].layer_deep/vscale);dxf.Add(line);
   }
  use_last=false;
 }
else
 {
  for(unsigned int j=0;j<GruntDefs[i].Description->Count;j++)
  {//text.Set(70,-(GruntDefs[i].layer_deep-GruntDefs[i].layer_amount)/vscale-(text.heigth+0.2)*(j+1)-0.1,GruntDefs[i].Description->Strings[j]);dxf.Add(text);
   mtext.AddLine(GruntDefs[i].Description->Strings[j]);
  }
   mtext.Set(70,-(GruntDefs[i].layer_deep-GruntDefs[i].layer_amount)/vscale-0.1);dxf.Add(mtext);
   double dp=(GruntDefs[i].layer_deep-GruntDefs[i].layer_amount)/vscale+mtext.text_height*GruntDefs[i].Description->Count*mtext.line_spasing_factor*5/3;
   line.Set(68,-GruntDefs[i].layer_deep/vscale,70,-dp);dxf.Add(line);
   line.Set(70,-dp,138,-dp);dxf.Add(line);
   ldeep=dp;
   use_last=true;
 }


}



}


void TForm1::DrawSamples(R14DXF &dxf)
{
LINE line(vertex(0,0),vertex(0,0));
line.params.layer_name="0";
line.params.color=0;
STEXT text(vertex(0,0),"Угол1","STANDART",GA_CENTER,VA_MIDDLE,0,10,2,"",0);
text.params.set(line.params);
text.heigth=2;
LWPOLYLINE polyline;
polyline.params.set(line.params);
polyline.flags=1;
polyline.constant_width=0;
HATCH hatch;
hatch.params.set(line.params);
hatch.fil_solid=true;
hatch.pattern.name="SOLID";
CIRCLE circle;
circle.params.set(line.params);
circle.params.color=4;
double vscale=RiftScale/1000.0f;
double deep;
char buff[10];
for (unsigned int i=0;i<SampleDefs.size();i++)
{
 if(SampleDefs[i].type==0)
  {
   deep=(SampleDefs[i].to+SampleDefs[i].from)/2;
   polyline.AddVertex(63.0,-deep/vscale+1,0,0,0);
   polyline.AddVertex(65.0,-deep/vscale+1,0,0,0);
   polyline.AddVertex(65.0,-deep/vscale-1,0,0,0);
   polyline.AddVertex(63.0,-deep/vscale-1,0,0,0);
   dxf.Add(polyline);
   hatch.boundaries.AddPolyLineBP(polyline,BP_POLYLINE|BP_EXTERNAL);
   dxf.Add(hatch);
   polyline.Clear();
   hatch.boundaries.Clear();
  }
 if(SampleDefs[i].type==1)
  {
   deep=(SampleDefs[i].to+SampleDefs[i].from)/2;
   polyline.AddVertex(64,-deep/vscale+1.1547,0,0,0);
   polyline.AddVertex(63,-deep/vscale -0.5774,0,0,0);
   polyline.AddVertex(65,-deep/vscale -0.5774,0,0,0);
   dxf.Add(polyline);
   hatch.boundaries.AddPolyLineBP(polyline,BP_POLYLINE|BP_EXTERNAL);
   dxf.Add(hatch);
   polyline.Clear();
   hatch.boundaries.Clear();
  }
  if(SampleDefs[i].type==2)
  {
   deep=(SampleDefs[i].to+SampleDefs[i].from)/2;
   circle.Set(64,-deep/vscale,1);dxf.Add(circle);
   text.heigth=1;text.galign=GA_CENTER;text.valign=VA_TOP;

   sprintf(buff,"%0.1f",SampleDefs[i].from);
   text.Set(64,-deep/vscale-1,buff);dxf.Add(text);
   text.heigth=2;text.galign=GA_CENTER;text.valign=VA_MIDDLE;
   continue;
  }
  line.Set(164,-deep/vscale,173,-deep/vscale);dxf.Add(line);
  if(SampleDefs[i].from==SampleDefs[i].to)
    {
     sprintf(buff,"%0.1f",SampleDefs[i].from);
     text.Set(168.5,-deep/vscale+text.heigth/2+0.1,buff);dxf.Add(text);

    }
  else
    {
     sprintf(buff,"%0.1f",SampleDefs[i].from);
     text.Set(168.5,-deep/vscale+text.heigth/2+0.1,buff);dxf.Add(text);
     sprintf(buff,"%0.1f",SampleDefs[i].to);
     text.Set(168.5,-deep/vscale-text.heigth/2-0.1,buff);dxf.Add(text);

    }



}


}



void TForm1::DrawWater(R14DXF &dxf)
{
LINE line(vertex(0,0),vertex(0,0));
line.params.layer_name="0";
line.params.color=0;
STEXT text(vertex(0,0),"Угол1","STANDART",GA_LEFT,VA_BASELINE,0,10,2,"",0);
text.params.set(line.params);
text.heigth=1.5;
LWPOLYLINE polyline;
polyline.params.set(line.params);
polyline.flags=1;
polyline.constant_width=0;
HATCH hatch;
hatch.params.set(line.params);
hatch.fil_solid=true;
hatch.pattern.name="SOLID";
double vscale=RiftScale/1000.0f;
double deep;
char buff[10];
if(RiftWaterAppeared!=-100)
 {text.galign=GA_LEFT;text.valign=VA_BOTTOM;text.rotation_angle=0;
  line.Set(138,-RiftWaterAppeared/vscale,150,-RiftWaterAppeared/vscale);dxf.Add(line);
  polyline.AddVertex(140,-RiftWaterAppeared/vscale,0,0,0);
  polyline.AddVertex(139,-RiftWaterAppeared/vscale+1.7320,0,0,0);
  polyline.AddVertex(141,-RiftWaterAppeared/vscale+1.7320,0,0,0);
  dxf.Add(polyline);
  hatch.boundaries.AddPolyLineBP(polyline,BP_POLYLINE|BP_EXTERNAL);
  dxf.Add(hatch);
  polyline.Clear();hatch.boundaries.Clear();
  sprintf(buff,"%0.1f",RiftWaterAppeared);
  text.Set(141,-RiftWaterAppeared/vscale+1.7320,buff);dxf.Add(text);
  text.galign=GA_LEFT;text.valign=VA_TOP;text.rotation_angle=0;
  text.Set(141,-RiftWaterAppeared/vscale+1.7320,RiftDataAppear.Trim());dxf.Add(text);
 }
else
 {text.galign=GA_CENTER;text.valign=VA_MIDDLE;text.rotation_angle=90;
  text.Set(144,-RiftDeep/2/vscale,"ВОДЫ НЕТ"); dxf.Add(text);
 }
if(RiftWaterStanded!=-100)
 {text.galign=GA_LEFT;text.valign=VA_BOTTOM;text.rotation_angle=0;
  line.Set(150,-RiftWaterStanded/vscale,162,-RiftWaterStanded/vscale);dxf.Add(line);
  polyline.AddVertex(152,-RiftWaterStanded/vscale,0,0,0);
  polyline.AddVertex(151,-RiftWaterStanded/vscale+1.7320,0,0,0);
  polyline.AddVertex(153,-RiftWaterStanded/vscale+1.7320,0,0,0);
  dxf.Add(polyline);
  hatch.boundaries.AddPolyLineBP(polyline,BP_POLYLINE|BP_EXTERNAL);
  dxf.Add(hatch);
  polyline.Clear();hatch.boundaries.Clear();
  sprintf(buff,"%0.1f",RiftWaterStanded);
  text.Set(153,-RiftWaterStanded/vscale+1.7320,buff);dxf.Add(text);
  text.galign=GA_LEFT;text.valign=VA_TOP;text.rotation_angle=0;
  text.Set(153,-RiftWaterStanded/vscale+1.7320,RiftDataStand.Trim());dxf.Add(text);

 }
else
 {text.galign=GA_CENTER;text.valign=VA_MIDDLE;text.rotation_angle=90;
  text.Set(156,-RiftDeep/2/vscale,"ВОДЫ НЕТ"); dxf.Add(text);
 }

}


void TForm1::DrawDimLine(R14DXF &dxf)
{
LINE line(vertex(0,0),vertex(0,0));
line.params.layer_name="0";
line.params.color=0;
STEXT text(vertex(0,0),"Угол1","STANDART",GA_LEFT,VA_MIDDLE,0,10,2,"",0);
text.params.set(line.params);
text.heigth=2;
LWPOLYLINE polyline;
polyline.params.set(line.params);
polyline.flags=1;
polyline.constant_width=0;
HATCH hatch;
hatch.params.set(line.params);
hatch.fil_solid=true;
hatch.pattern.name="SOLID";
double vscale=RiftScale/1000.0f;
double deep;
char buff[10];
int dcount=(int)(RiftDeep/vscale/10);
double currdeep;
bool usehatch=true;

int itemp=(int)(RiftScale/100);
double dtemp=RiftScale/100;
AnsiString format;
if(dtemp==(double)itemp)
 {format="%0.0f" ; }
else
 { format="%0.1f"; }
for(int i=0;i<dcount;i++)
{ polyline.AddVertex(0,-i*10,0,0,0);
  polyline.AddVertex(2,-i*10,0,0,0);
  polyline.AddVertex(2,-(i+1)*10,0,0,0);
  polyline.AddVertex(0,-(i+1)*10,0,0,0);
  dxf.Add(polyline);


  if(usehatch==true)
  {
  hatch.boundaries.AddPolyLineBP(polyline,BP_POLYLINE|BP_EXTERNAL);dxf.Add(hatch);
  hatch.boundaries.Clear();
  }
  usehatch=!usehatch;
  polyline.Clear();
  if (i==0)
   { text.galign=GA_LEFT;text.valign=VA_TOP;
   }
  else
   { sprintf(buff,format.c_str(),i*RiftScale/100);
     text.galign=GA_LEFT;text.valign=VA_MIDDLE;
     text.Set(3,-i*10,buff);dxf.Add(text);
   }


}
  double dt1=-dcount*10;
  double dt2=-RiftDeep/vscale;
  if(dt1!=dt2)
  {
  polyline.AddVertex(0,-dcount*10,0,0,0);
  polyline.AddVertex(2,-dcount*10,0,0,0);
  polyline.AddVertex(2,-RiftDeep/vscale,0,0,0);
  polyline.AddVertex(0,-RiftDeep/vscale,0,0,0);
  dxf.Add(polyline);
  if(usehatch==true)
  {
  hatch.boundaries.AddPolyLineBP(polyline,BP_POLYLINE|BP_EXTERNAL);dxf.Add(hatch);
  hatch.boundaries.Clear();
  }
  polyline.Clear();
  }
  sprintf(buff,format.c_str(),dcount*RiftScale/100);
  text.galign=GA_LEFT;text.valign=VA_BASELINE;
  text.Set(3,-dcount*10,buff);dxf.Add(text);


}
void __fastcall TForm1::DeleteSampleBTNClick(TObject *Sender)
{
int delete_index=SampleGrid->Row-1;
if(delete_index>=0)
 {
  if(MessageDlg("Удалить отбор ?",mtConfirmation,TMsgDlgButtons() << mbYes<<mbNo,0)==mrYes)
    {
     SampleDefs_it=SampleDefs.begin()+delete_index;
     SampleDefs.erase(SampleDefs_it);
      FillSampleGrid();
    };

 }

}
//---------------------------------------------------------------------------

void __fastcall TForm1::DeleteLayerBTNClick(TObject *Sender)
{

int delete_index=LayerGrid->Row-1;
if(delete_index>=0)
 {
  if(MessageDlg("Удалить слой ?",mtConfirmation,TMsgDlgButtons() << mbYes<<mbNo,0)==mrYes)
    {
    GruntDefs_it=GruntDefs.begin()+delete_index;
    GruntDefs.erase(GruntDefs_it);
    Check();
    FillLayerGrid();
    };

 }

}
//---------------------------------------------------------------------------

void TForm1::FillStatZondGrid(void)
{
StatZondElev->Text=FloatToStr(RiftAltitude);






}
