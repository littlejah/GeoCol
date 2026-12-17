object Form1: TForm1
  Left = 358
  Top = 122
  Width = 870
  Height = 500
  Caption = #1043#1077#1086#1083#1086#1075#1080#1095#1077#1089#1082#1072#1103' '#1082#1086#1083#1086#1085#1082#1072
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  OldCreateOrder = False
  PixelsPerInch = 96
  TextHeight = 13
  object tsh: TPageControl
    Left = 8
    Top = 8
    Width = 809
    Height = 441
    ActivePage = Recviz
    TabIndex = 0
    TabOrder = 0
    object Recviz: TTabSheet
      Caption = #1056#1077#1082#1074#1080#1079#1080#1090#1099
      object Number: TLabeledEdit
        Left = 96
        Top = 32
        Width = 57
        Height = 21
        EditLabel.Width = 34
        EditLabel.Height = 13
        EditLabel.Caption = #1053#1086#1084#1077#1088
        LabelPosition = lpLeft
        LabelSpacing = 3
        TabOrder = 0
      end
      object Altitude: TLabeledEdit
        Left = 96
        Top = 56
        Width = 57
        Height = 21
        EditLabel.Width = 75
        EditLabel.Height = 13
        EditLabel.Caption = #1054#1090#1084#1077#1090#1082#1072' '#1091#1089#1090#1100#1103
        LabelPosition = lpLeft
        LabelSpacing = 3
        TabOrder = 1
      end
      object Date: TLabeledEdit
        Left = 96
        Top = 80
        Width = 57
        Height = 21
        EditLabel.Width = 76
        EditLabel.Height = 13
        EditLabel.Caption = #1044#1072#1090#1072' '#1087#1088#1086#1093#1086#1076#1082#1080
        LabelPosition = lpLeft
        LabelSpacing = 3
        TabOrder = 2
      end
      object Deep: TLabeledEdit
        Left = 96
        Top = 104
        Width = 57
        Height = 21
        EditLabel.Width = 41
        EditLabel.Height = 13
        EditLabel.Caption = #1043#1083#1091#1073#1080#1085#1072
        LabelPosition = lpLeft
        LabelSpacing = 3
        TabOrder = 3
      end
      object Maker: TLabeledEdit
        Left = 96
        Top = 208
        Width = 153
        Height = 21
        EditLabel.Width = 48
        EditLabel.Height = 13
        EditLabel.Caption = #1057#1086#1089#1090#1072#1074#1080#1083
        LabelPosition = lpLeft
        LabelSpacing = 3
        TabOrder = 9
      end
      object Checker: TLabeledEdit
        Left = 96
        Top = 232
        Width = 153
        Height = 21
        EditLabel.Width = 50
        EditLabel.Height = 13
        EditLabel.Caption = #1055#1088#1086#1074#1077#1088#1080#1083
        LabelPosition = lpLeft
        LabelSpacing = 3
        TabOrder = 10
      end
      object WaterAppear: TLabeledEdit
        Left = 280
        Top = 80
        Width = 57
        Height = 21
        EditLabel.Width = 96
        EditLabel.Height = 13
        EditLabel.Caption = #1042#1086#1076#1072' '#1087#1086#1103#1074#1080#1074#1096#1072#1103#1089#1103
        LabelPosition = lpLeft
        LabelSpacing = 3
        TabOrder = 5
      end
      object WaterStand: TLabeledEdit
        Left = 280
        Top = 104
        Width = 57
        Height = 21
        EditLabel.Width = 112
        EditLabel.Height = 13
        EditLabel.Caption = #1042#1086#1076#1072' '#1091#1089#1090#1072#1085#1086#1074#1080#1074#1096#1072#1103#1089#1103
        LabelPosition = lpLeft
        LabelSpacing = 3
        TabOrder = 6
      end
      object ColumnScale: TLabeledEdit
        Left = 96
        Top = 128
        Width = 57
        Height = 21
        EditLabel.Width = 58
        EditLabel.Height = 13
        EditLabel.Caption = #1052#1072#1089#1096#1090#1072#1073' 1:'
        LabelPosition = lpLeft
        LabelSpacing = 3
        TabOrder = 4
        Text = '100'
      end
      object LoadBtn: TButton
        Left = 296
        Top = 232
        Width = 81
        Height = 25
        Caption = #1047#1072#1075#1088#1091#1079#1080#1090#1100
        TabOrder = 11
        OnClick = LoadBtnClick
      end
      object SaveBtn: TButton
        Left = 384
        Top = 232
        Width = 81
        Height = 25
        Caption = #1057#1086#1093#1088#1072#1085#1080#1090#1100
        TabOrder = 12
        OnClick = SaveBtnClick
      end
      object MakeDxfBtn: TButton
        Left = 472
        Top = 232
        Width = 81
        Height = 25
        Caption = 'DXF'
        TabOrder = 13
        OnClick = MakeDxfBtnClick
      end
      object DataAppear: TLabeledEdit
        Left = 368
        Top = 80
        Width = 57
        Height = 21
        EditLabel.Width = 26
        EditLabel.Height = 13
        EditLabel.Caption = #1044#1072#1090#1072
        LabelPosition = lpLeft
        LabelSpacing = 3
        TabOrder = 7
      end
      object DataStand: TLabeledEdit
        Left = 368
        Top = 104
        Width = 57
        Height = 21
        EditLabel.Width = 26
        EditLabel.Height = 13
        EditLabel.Caption = #1044#1072#1090#1072
        LabelPosition = lpLeft
        LabelSpacing = 3
        TabOrder = 8
      end
    end
    object Litology: TTabSheet
      Caption = #1051#1080#1090#1086#1083#1086#1075#1080#1103
      ImageIndex = 1
      object Layers: TGroupBox
        Left = 16
        Top = 16
        Width = 753
        Height = 185
        Caption = #1057#1083#1086#1080
        TabOrder = 0
        object LayerGrid: TStringGrid
          Left = 16
          Top = 16
          Width = 641
          Height = 161
          ColCount = 6
          DefaultColWidth = 50
          DefaultRowHeight = 16
          RowCount = 2
          TabOrder = 0
          ColWidths = (
            50
            50
            74
            83
            63
            311)
        end
        object AddLayerBtn: TButton
          Left = 664
          Top = 16
          Width = 81
          Height = 25
          Caption = #1044#1086#1073#1072#1074'. '#1089#1083#1086#1081
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clRed
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
          TabOrder = 1
          OnClick = AddLayerBtnClick
        end
        object LayerEditBTN: TButton
          Left = 664
          Top = 48
          Width = 81
          Height = 25
          Caption = #1056#1077#1076#1072#1082#1090#1080#1088#1086#1074#1072#1090#1100
          TabOrder = 2
          OnClick = LayerEditBTNClick
        end
        object DeleteLayerBTN: TButton
          Left = 664
          Top = 80
          Width = 81
          Height = 25
          Caption = #1059#1076#1072#1083#1080#1090#1100
          TabOrder = 3
          OnClick = DeleteLayerBTNClick
        end
      end
      object Samples: TGroupBox
        Left = 16
        Top = 200
        Width = 753
        Height = 185
        Caption = #1054#1090#1073#1086#1088#1099
        TabOrder = 1
        object SampleGrid: TStringGrid
          Left = 16
          Top = 16
          Width = 641
          Height = 161
          ColCount = 4
          DefaultColWidth = 50
          DefaultRowHeight = 16
          RowCount = 2
          TabOrder = 0
          ColWidths = (
            50
            50
            46
            83)
        end
        object AddSampleBtn: TButton
          Left = 664
          Top = 16
          Width = 81
          Height = 25
          Caption = #1044#1086#1073#1072#1074'. '#1086#1090#1073#1086#1088
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clRed
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
          TabOrder = 1
          OnClick = AddSampleBtnClick
        end
        object SampleEditBtn: TButton
          Left = 664
          Top = 48
          Width = 81
          Height = 25
          Caption = #1056#1077#1076#1072#1082#1090#1080#1088#1086#1074#1072#1090#1100
          TabOrder = 2
          OnClick = SampleEditBtnClick
        end
        object DeleteSampleBTN: TButton
          Left = 664
          Top = 80
          Width = 81
          Height = 25
          Caption = #1059#1076#1072#1083#1080#1090#1100
          TabOrder = 3
          OnClick = DeleteSampleBTNClick
        end
      end
    end
    object StatZond: TTabSheet
      Caption = #1057#1090#1072#1090'.'#1047#1086#1085#1076#1080#1088#1086#1074#1072#1085#1080#1077
      ImageIndex = 3
      object Label1: TLabel
        Left = 416
        Top = 40
        Width = 65
        Height = 13
        Caption = #1064#1072#1075' '#1075#1083#1091#1073#1080#1085#1099
      end
      object StatZondGrid: TStringGrid
        Left = 208
        Top = 32
        Width = 201
        Height = 353
        ColCount = 3
        DefaultRowHeight = 16
        FixedCols = 0
        RowCount = 2
        Options = [goFixedVertLine, goFixedHorzLine, goVertLine, goHorzLine, goRangeSelect, goEditing]
        TabOrder = 0
      end
      object StationType: TLabeledEdit
        Left = 96
        Top = 32
        Width = 81
        Height = 21
        EditLabel.Width = 74
        EditLabel.Height = 13
        EditLabel.Caption = #1058#1080#1087' '#1091#1089#1090#1072#1085#1086#1074#1082#1080
        LabelPosition = lpLeft
        LabelSpacing = 3
        TabOrder = 1
        Text = #1055#1048#1050#1040'-17'
      end
      object StatZondDate: TLabeledEdit
        Left = 96
        Top = 56
        Width = 81
        Height = 21
        EditLabel.Width = 26
        EditLabel.Height = 13
        EditLabel.Caption = #1044#1072#1090#1072
        LabelPosition = lpLeft
        LabelSpacing = 3
        TabOrder = 2
      end
      object StatZondElev: TLabeledEdit
        Left = 96
        Top = 80
        Width = 81
        Height = 21
        EditLabel.Width = 75
        EditLabel.Height = 13
        EditLabel.Caption = #1054#1090#1084#1077#1090#1082#1072' '#1091#1089#1090#1100#1103
        LabelPosition = lpLeft
        LabelSpacing = 3
        TabOrder = 3
      end
      object Contract: TLabeledEdit
        Left = 96
        Top = 104
        Width = 81
        Height = 21
        EditLabel.Width = 44
        EditLabel.Height = 13
        EditLabel.Caption = #1044#1086#1075#1086#1074#1086#1088
        LabelPosition = lpLeft
        LabelSpacing = 3
        TabOrder = 4
      end
      object StatZondDeepStep: TComboBox
        Left = 488
        Top = 32
        Width = 105
        Height = 21
        ItemHeight = 13
        ItemIndex = 1
        TabOrder = 5
        Text = '0.2'
        Items.Strings = (
          '0.1'
          '0.2'
          '0.5'
          '1')
      end
    end
    object Settings: TTabSheet
      Caption = #1053#1072#1089#1090#1088#1086#1081#1082#1080
      ImageIndex = 2
      object HatchPreview: TImage
        Left = 344
        Top = 56
        Width = 100
        Height = 100
      end
      object Grunt: TListBox
        Left = 32
        Top = 56
        Width = 145
        Height = 193
        ItemHeight = 13
        TabOrder = 0
        OnClick = GruntClick
      end
      object Hatch: TListBox
        Left = 184
        Top = 56
        Width = 145
        Height = 193
        ItemHeight = 13
        TabOrder = 1
        OnDblClick = HatchDblClick
      end
      object AssocButt: TButton
        Left = 424
        Top = 192
        Width = 97
        Height = 25
        Caption = #1040#1089#1089#1086#1094#1080#1072#1094#1080#1103
        TabOrder = 2
        OnClick = AssocButtClick
      end
      object Button1: TButton
        Left = 424
        Top = 216
        Width = 97
        Height = 25
        Caption = #1057#1086#1093#1088#1072#1085#1080#1090#1100
        TabOrder = 3
        OnClick = Button1Click
      end
      object Angle: TLabeledEdit
        Left = 384
        Top = 192
        Width = 33
        Height = 21
        EditLabel.Width = 25
        EditLabel.Height = 13
        EditLabel.Caption = #1059#1075#1086#1083
        LabelPosition = lpLeft
        LabelSpacing = 3
        TabOrder = 4
        Text = '0'
      end
      object Scale: TLabeledEdit
        Left = 384
        Top = 216
        Width = 33
        Height = 21
        EditLabel.Width = 46
        EditLabel.Height = 13
        EditLabel.Caption = #1052#1072#1089#1096#1090#1072#1073
        LabelPosition = lpLeft
        LabelSpacing = 3
        TabOrder = 5
        Text = '1'
      end
    end
  end
  object OpenDialog1: TOpenDialog
    DefaultExt = '*.col'
    Filter = #1043#1077#1086#1083#1086#1075#1080#1095#1077#1089#1082#1072#1103' '#1082#1086#1083#1086#1085#1082#1072'(*.col)|*.col'
    Left = 528
    Top = 304
  end
  object SaveDialog1: TSaveDialog
    DefaultExt = '.col'
    Filter = #1043#1077#1086#1083#1086#1075#1080#1095#1077#1089#1082#1072#1103' '#1082#1086#1083#1086#1085#1082#1072'(*.col)|*.col'
    Left = 584
    Top = 304
  end
  object SaveDialog2: TSaveDialog
    DefaultExt = '.dxf'
    Filter = 'DXF(*.dxf)|*.dxf'
    Left = 616
    Top = 304
  end
end
