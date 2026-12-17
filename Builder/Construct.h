//---------------------------------------------------------------------------

#ifndef ConstructH
#define ConstructH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ComCtrls.hpp>
#include <Dictionary.h>
//---------------------------------------------------------------------------
class TForm3 : public TForm
{
__published:	// IDE-managed Components
        TMemo *Description;
        TTabControl *PropName;
        TButton *Button1;
        TListBox *Props;
        TButton *Button2;
        void __fastcall Button1Click(TObject *Sender);
        void __fastcall PropNameChange(TObject *Sender);
        void __fastcall FormShow(TObject *Sender);
        void __fastcall PropsDblClick(TObject *Sender);
        void __fastcall Button2Click(TObject *Sender);
private:	// User declarations
public:		// User declarations
        __fastcall TForm3(TComponent* Owner);
        int use;
        int adds;
        int Curr_line;
        Dict dicts[15];
};
//---------------------------------------------------------------------------
extern PACKAGE TForm3 *Form3;
//---------------------------------------------------------------------------
#endif
