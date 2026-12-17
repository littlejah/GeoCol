object Form3: TForm3
  Left = 413
  Top = 176
  Width = 445
  Height = 384
  Caption = #1050#1086#1085#1089#1090#1088#1091#1082#1090#1086#1088' '#1086#1087#1080#1089#1072#1085#1080#1103' '#1075#1088#1091#1085#1090#1072
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  OldCreateOrder = False
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Description: TMemo
    Left = 32
    Top = 232
    Width = 249
    Height = 105
    Lines.Strings = (
      '')
    TabOrder = 0
  end
  object PropName: TTabControl
    Left = 16
    Top = 16
    Width = 401
    Height = 209
    MultiLine = True
    TabOrder = 1
    Tabs.Strings = (
      #1062#1074#1077#1090
      #1042#1083#1072#1078#1085#1086#1089#1090#1100' '#1080' '#1082#1086#1085#1089#1080#1089#1090#1077#1085#1094#1080#1103
      #1053#1072#1073#1091#1093#1072#1077#1084#1086#1089#1090#1100
      #1055#1083#1086#1090#1085#1086#1089#1090#1100' '#1080' '#1087#1088#1086#1095#1085#1086#1089#1090#1100
      #1055#1088#1086#1089#1083#1086#1080
      #1057#1090#1088#1091#1082#1090#1091#1088#1072
      #1042#1082#1083#1102#1095#1077#1085#1080#1103
      #1042#1090#1086#1088#1080#1095#1085#1099#1077' '#1080#1079#1084#1077#1085#1077#1085#1080#1103
      #1047#1072#1087#1086#1083#1085#1080#1090#1077#1083#1100)
    TabIndex = 0
    OnChange = PropNameChange
    object Props: TListBox
      Left = 16
      Top = 64
      Width = 329
      Height = 121
      ItemHeight = 13
      TabOrder = 0
      OnDblClick = PropsDblClick
    end
    object Button2: TButton
      Left = 360
      Top = 160
      Width = 25
      Height = 25
      Caption = ','
      TabOrder = 1
      OnClick = Button2Click
    end
  end
  object Button1: TButton
    Left = 328
    Top = 312
    Width = 81
    Height = 25
    Caption = 'OK'
    TabOrder = 2
    OnClick = Button1Click
  end
end
