object Form2: TForm2
  Left = 378
  Top = 154
  Width = 401
  Height = 356
  Caption = #1057#1083#1086#1080
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  OldCreateOrder = False
  PixelsPerInch = 96
  TextHeight = 13
  object GroundTypeLablel: TLabel
    Left = 112
    Top = 96
    Width = 55
    Height = 13
    Caption = #1058#1080#1087' '#1075#1088#1091#1085#1090#1072
  end
  object DescLabel: TLabel
    Left = 40
    Top = 112
    Width = 50
    Height = 13
    Caption = #1054#1087#1080#1089#1072#1085#1080#1077
  end
  object LayerPower: TLabeledEdit
    Left = 168
    Top = 16
    Width = 49
    Height = 21
    EditLabel.Width = 83
    EditLabel.Height = 13
    EditLabel.Caption = #1052#1086#1097#1085#1086#1089#1090#1100' '#1089#1083#1086#1103' '
    LabelPosition = lpLeft
    LabelSpacing = 3
    TabOrder = 0
    OnExit = LayerPowerExit
  end
  object DeepBase: TLabeledEdit
    Left = 24
    Top = 288
    Width = 49
    Height = 21
    EditLabel.Width = 149
    EditLabel.Height = 13
    EditLabel.Caption = #1043#1083#1091#1073#1080#1085#1072' '#1079#1072#1083#1077#1075#1072#1085#1080#1103' '#1087#1086#1076#1086#1096#1074#1099' '
    LabelPosition = lpLeft
    LabelSpacing = 3
    TabOrder = 1
    Visible = False
  end
  object StratIdx1: TLabeledEdit
    Left = 168
    Top = 40
    Width = 49
    Height = 21
    EditLabel.Width = 140
    EditLabel.Height = 13
    EditLabel.Caption = #1057#1090#1088#1072#1090#1080#1075#1088#1072#1092#1080#1095#1077#1089#1082#1080#1081' '#1080#1085#1076#1077#1082#1089
    LabelPosition = lpLeft
    LabelSpacing = 3
    TabOrder = 2
  end
  object StratIdx2: TEdit
    Left = 224
    Top = 48
    Width = 33
    Height = 21
    TabOrder = 3
  end
  object StratIdx3: TEdit
    Left = 264
    Top = 40
    Width = 49
    Height = 21
    TabOrder = 4
  end
  object GroundTypeCB: TComboBox
    Left = 168
    Top = 72
    Width = 209
    Height = 21
    ItemHeight = 13
    TabOrder = 5
    OnSelect = GroundTypeCBSelect
  end
  object Description: TMemo
    Left = 48
    Top = 128
    Width = 249
    Height = 105
    TabOrder = 6
  end
  object ConstructBtn: TButton
    Left = 112
    Top = 96
    Width = 75
    Height = 25
    Caption = #1050#1086#1085#1089#1090#1088#1091#1082#1090#1086#1088
    TabOrder = 7
    OnClick = ConstructBtnClick
  end
  object OK: TButton
    Left = 176
    Top = 248
    Width = 57
    Height = 25
    Caption = 'OK'
    TabOrder = 8
    OnClick = OKClick
  end
  object CloseBTN: TButton
    Left = 232
    Top = 248
    Width = 65
    Height = 25
    Caption = #1047#1072#1082#1088#1099#1090#1100
    TabOrder = 9
    OnClick = CloseBTNClick
  end
  object AddGruntDefButt: TButton
    Left = 304
    Top = 208
    Width = 65
    Height = 25
    Caption = #1044#1086#1073'.'#1089#1083#1086#1081
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'MS Sans Serif'
    Font.Style = []
    ParentFont = False
    TabOrder = 10
    OnClick = AddGruntDefButtClick
  end
end
