object Form4: TForm4
  Left = 385
  Top = 134
  Width = 402
  Height = 200
  Caption = #1054#1090#1073#1086#1088#1099
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  OldCreateOrder = False
  PixelsPerInch = 96
  TextHeight = 13
  object IntFrom: TLabeledEdit
    Left = 80
    Top = 32
    Width = 41
    Height = 21
    EditLabel.Width = 66
    EditLabel.Height = 13
    EditLabel.Caption = #1048#1085#1090#1077#1088#1074#1072#1083' '#1086#1090':'
    LabelPosition = lpLeft
    LabelSpacing = 3
    TabOrder = 0
  end
  object IntTo: TLabeledEdit
    Left = 152
    Top = 32
    Width = 41
    Height = 21
    EditLabel.Width = 15
    EditLabel.Height = 13
    EditLabel.Caption = #1076#1086':'
    LabelPosition = lpLeft
    LabelSpacing = 3
    TabOrder = 1
  end
  object OkBtn: TButton
    Left = 208
    Top = 96
    Width = 49
    Height = 25
    Caption = 'Ok'
    TabOrder = 2
    OnClick = OkBtnClick
  end
  object AddBtn: TButton
    Left = 256
    Top = 96
    Width = 73
    Height = 25
    Caption = #1044#1086#1073#1072#1074#1080#1090#1100
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'MS Sans Serif'
    Font.Style = []
    ParentFont = False
    TabOrder = 3
    OnClick = AddBtnClick
  end
  object SampleType: TRadioGroup
    Left = 8
    Top = 72
    Width = 185
    Height = 73
    ItemIndex = 0
    Items.Strings = (
      #1052#1086#1085#1086#1083#1080#1090
      #1053#1072#1088#1091#1096#1077#1085#1085#1072#1103' '#1087#1086#1088#1086#1076#1072
      #1054#1090#1073#1086#1088' '#1074#1086#1076#1099)
    TabOrder = 4
    OnClick = SampleTypeClick
  end
  object CloseBtn: TButton
    Left = 208
    Top = 136
    Width = 97
    Height = 25
    Caption = #1047#1072#1082#1088#1099#1090#1100
    TabOrder = 5
    OnClick = CloseBtnClick
  end
end
