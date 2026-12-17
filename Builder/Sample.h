//---------------------------------------------------------------------------

#ifndef SampleH
#define SampleH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ExtCtrls.hpp>
#include "GRUNT_DEF.h"

//---------------------------------------------------------------------------
class TForm4 : public TForm
{
__published:	// IDE-managed Components
        TLabeledEdit *IntFrom;
        TLabeledEdit *IntTo;
        TButton *OkBtn;
        TButton *AddBtn;
        TRadioGroup *SampleType;
        TButton *CloseBtn;
        void __fastcall CloseBtnClick(TObject *Sender);
        void __fastcall AddBtnClick(TObject *Sender);
        void __fastcall OkBtnClick(TObject *Sender);
        void __fastcall SampleTypeClick(TObject *Sender);

private:	// User declarations
public:		// User declarations
        __fastcall TForm4(TComponent* Owner);
        int curr_sample;
        void ClearForm(void);
        void FillForm(TSample_Definition &Sample,int Index);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm4 *Form4;
//---------------------------------------------------------------------------
#endif
