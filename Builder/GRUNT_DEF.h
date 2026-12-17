#ifndef GRUNTDEFH
#define GRUNTDEFH
class TSample_Definition
{
public:
double from;
double to;
int type;
};



class TGrunt_Definition
{
public:
double layer_deep;
double layer_amount;
AnsiString Strat1,Strat2,Strat3;
AnsiString HatchName;
int HatchIdx;
double hatch_angle,hatch_scale;
int GruntIdx;
TStringList *Description;
TGrunt_Definition(void)
{
Description=new TStringList;
};

};




#endif

