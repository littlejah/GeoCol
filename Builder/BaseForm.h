//---------------------------------------------------------------------------

#ifndef BaseFormH
#define BaseFormH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ComCtrls.hpp>
#include <Grids.hpp>
#include "dxf2000\dxf2dr14.h"
#include <litolog.h>

#include <ExtCtrls.hpp>

#include "dictionary.h"
#include <Dialogs.hpp>
struct hatch_assoc
 {int grunt_idx;
  int hatch_idx;
  AnsiString grunt_name;
  AnsiString hatch_name;
  float angle;
  float scale;
 };

//---------------------------------------------------------------------------
class TForm1 : public TForm
{
__published:	// IDE-managed Components
        TPageControl *tsh;
        TTabSheet *Recviz;
        TTabSheet *Litology;
        TGroupBox *Layers;
        TGroupBox *Samples;
        TStringGrid *LayerGrid;
        TStringGrid *SampleGrid;
        TButton *AddLayerBtn;
        TButton *AddSampleBtn;
        TTabSheet *Settings;
        TListBox *Grunt;
        TImage *HatchPreview;
        TListBox *Hatch;
        TButton *AssocButt;
        TButton *Button1;
        TLabeledEdit *Angle;
        TLabeledEdit *Scale;
        TButton *LayerEditBTN;
        TButton *SampleEditBtn;
        TLabeledEdit *Number;
        TLabeledEdit *Altitude;
        TLabeledEdit *Date;
        TLabeledEdit *Deep;
        TLabeledEdit *Maker;
        TLabeledEdit *Checker;
        TLabeledEdit *WaterAppear;
        TLabeledEdit *WaterStand;
        TLabeledEdit *ColumnScale;
        TButton *LoadBtn;
        TButton *SaveBtn;
        TButton *MakeDxfBtn;
        TOpenDialog *OpenDialog1;
        TSaveDialog *SaveDialog1;
        TSaveDialog *SaveDialog2;
        TLabeledEdit *DataAppear;
        TLabeledEdit *DataStand;
        TButton *DeleteLayerBTN;
        TButton *DeleteSampleBTN;
        TTabSheet *StatZond;
        TStringGrid *StatZondGrid;
        TLabeledEdit *StationType;
        TLabeledEdit *StatZondDate;
        TLabeledEdit *StatZondElev;
        TLabeledEdit *Contract;
        TComboBox *StatZondDeepStep;
        TLabel *Label1;
        void __fastcall AddLayerBtnClick(TObject *Sender);
        void __fastcall HatchDblClick(TObject *Sender);
        void __fastcall AssocButtClick(TObject *Sender);
        void __fastcall GruntClick(TObject *Sender);
        void __fastcall Button1Click(TObject *Sender);
        void __fastcall LayerEditBTNClick(TObject *Sender);
        void __fastcall AddSampleBtnClick(TObject *Sender);
        void __fastcall SampleEditBtnClick(TObject *Sender);
        void __fastcall SaveBtnClick(TObject *Sender);
        void __fastcall LoadBtnClick(TObject *Sender);
        void __fastcall MakeDxfBtnClick(TObject *Sender);
        void __fastcall DeleteSampleBTNClick(TObject *Sender);
        void __fastcall DeleteLayerBTNClick(TObject *Sender);
private:	// User declarations
public:		// User declarations
        __fastcall TForm1(TComponent* Owner);
        vector<hatch_assoc>  association;
        vector<pattern_data> hatch_patterns;
        AnsiString PatFileName;
        bool LoadPatterns(void);
        void SaveAssociations();
        void LoadAssociations();
        Dict Grunt_dic;
        void VisualizeHatch(Graphics::TCanvas* Canvas,int hatch_idx);
        void VisualizeLine(Graphics::TCanvas* Canvas,pattern_line &line);
        vector<TGrunt_Definition> GruntDefs;
        vector<TGrunt_Definition>::iterator GruntDefs_it;
        vector<TSample_Definition> SampleDefs;
        vector<TSample_Definition>::iterator SampleDefs_it;
        void FillLayerGrid(void);
        void FillSampleGrid(void);
        void FillStatZondGrid(void);
        AnsiString RiftNumber;
        double RiftAltitude;
        AnsiString RiftDate;
        double RiftDeep;
        double RiftScale;
        double RiftWaterAppeared;
        AnsiString RiftDataAppear;
        double RiftWaterStanded;
        AnsiString RiftDataStand;
        AnsiString RiftMaker;
        AnsiString RiftChecker;
        AnsiString AppDir;
        void GetRiftAttribs(void);
        void SetRiftAttribs(void);
        bool SaveData(AnsiString FileName);
        bool SaveDataOld(AnsiString FileName);
        bool LoadData(AnsiString FileName);
        bool DxfWrite(AnsiString FileName);
        void DrawHeader(R14DXF &dxf);
        void DrawLitology(R14DXF &dxf);
        void DrawGrid(R14DXF &dxf);
        void DrawDescription(R14DXF &dxf);
        void DrawSamples(R14DXF &dxf);
        void DrawWater(R14DXF &dxf);
        void DrawDimLine(R14DXF &dxf);
        void Check(void);
        double deep_step;

};
//---------------------------------------------------------------------------
extern PACKAGE TForm1 *Form1;
//---------------------------------------------------------------------------
#endif
