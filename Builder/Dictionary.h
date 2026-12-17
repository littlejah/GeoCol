//---------------------------------------------------------------------------

#ifndef DictionaryH
#define DictionaryH
#include <vector.h>
#include <dstring.h>
#include <fstream.h>
#include <iomanip.h>

struct Dictionary_record
  {AnsiString value;
   AnsiString End[3];
   short  UsingEnd;
  };



class Dict
{
public:
//TStrings *list;
AnsiString filename;
vector<Dictionary_record> records;

Dict(void);
Dict(AnsiString FileName);
void SetFileName(AnsiString FileName);
bool Load();
void FilStringList(TStrings *Strings);
void FilStringListEx(TStrings *Strings,int use);
};


Dict::Dict(void)
{
//list=new TStrings;
};
Dict::Dict(AnsiString FileName)
{
filename=FileName;
};


void Dict::SetFileName(AnsiString FileName)
{
filename=FileName;
} ;

bool Dict::Load()
{
ifstream  file(filename.c_str());
if(file.is_open()==false)
{return false;}
Dictionary_record rec;
char Buff;
AnsiString data;
file>>Buff;
while(Buff!=0)
{
data="";
while (Buff!=';'){data=data+Buff;file.get(Buff);}
rec.value=data;data="";file>>Buff;
while (Buff!=';'){data=data+Buff;file>>Buff;}
rec.End[0]=data;data="";file>>Buff;
while (Buff!=';'){data=data+Buff;file>>Buff;}
rec.End[1]=data;data="";file>>Buff;
while (Buff!=';'){data=data+Buff;file>>Buff;}
rec.End[2]=data;data="";file>>Buff;
while (Buff!=';'){data=data+Buff;file>>Buff;}
if(data=="")break;
rec.UsingEnd=StrToInt(data);data="";file>>Buff;
records.push_back(rec);

};
return true;
}
void Dict::FilStringList(TStrings *Strings)
{
Strings->Clear();
for(unsigned int i=0;i<records.size();i++)
{
Strings->Add(records[i].value);
}
}



void Dict::FilStringListEx(TStrings *Strings,int use)
{
Strings->Clear();
for(unsigned int i=0;i<records.size();i++)
{
if(records[i].End[use-1]!="NULL")Strings->Add(records[i].value+records[i].End[use-1]);
else Strings->Add(records[i].value);
}
}


//---------------------------------------------------------------------------
#endif
