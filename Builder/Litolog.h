//---------------------------------------------------------------------------

#ifndef LitologH
#define LitologH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ExtCtrls.hpp>
#include <System.hpp>
#include "Dictionary.h"
#include "GRUNT_DEF.h"
#include "dxf2000/dxf2dr14.h"
//---------------------------------------------------------------------------
class TForm2 : public TForm
{
__published:	// IDE-managed Components
        TLabeledEdit *LayerPower;
        TLabeledEdit *DeepBase;
        TLabeledEdit *StratIdx1;
        TEdit *StratIdx2;
        TEdit *StratIdx3;
        TComboBox *GroundTypeCB;
        TLabel *GroundTypeLablel;
        TMemo *Description;
        TLabel *DescLabel;
        TButton *ConstructBtn;
        TButton *OK;
        TButton *CloseBTN;
        TButton *AddGruntDefButt;
        void __fastcall GroundTypeCBSelect(TObject *Sender);
        void __fastcall ConstructBtnClick(TObject *Sender);
        void __fastcall OKClick(TObject *Sender);
        void __fastcall AddGruntDefButtClick(TObject *Sender);
        void __fastcall LayerPowerExit(TObject *Sender);
        void __fastcall CloseBTNClick(TObject *Sender);
private:	// User declarations
public:		// User declarations
        __fastcall TForm2(TComponent* Owner);
        int grunt_selected;
        int curr_index;
        Dict Grunt;
        double last_deep;
        void AddGruntDef(void);
        void FillForm(TGrunt_Definition &GruntDef,int index);
        void ClearForm(void);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm2 *Form2;
//---------------------------------------------------------------------------
#endif
