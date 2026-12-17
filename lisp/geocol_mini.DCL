// диалоговое окно настроек программы geocol
// Создан: 08.07.2004
// Создатель - Абазян Арсен
// email - ars_s@tula.net

GeoColLayerOtborDialog: dialog {
	label		= "Характеристики слоев и отборов";
	:row {
		:boxed_column {
			label			= "Слои";

			: popup_list {
				label		= "";
				key			= "curr_layer";
				width		= 30;
				value		= "0";
			}
	
			:toggle {
				label		= "активен";
				key			= "layer_enable";
				value		= 0;

			}

			:edit_box {
				label		= "стратиграф. индекс:";
				key			= "index";
				edit_width	= 20;
				value		= "";
			}

			:edit_box {
				label		= "мощность слоя:";
				key			= "power";
				edit_width	= 20;
				value		= "";
			}

	
			:edit_box {
				label		= "характеристика грунтов:";
				key			= "char";
				edit_width	= 20;
				value		= "";
					
			
			}	
		}
	}
	
	:row {
		:boxed_column {
			label			= "Отборы";
			: popup_list {
				label		= "";
				key			= "curr_otbor";
				width		= 30;
				value		= "0";
			}

			:toggle {
				label		= "активен";
				key			= "otbor_enable";
				value		= 0;

			}

			:edit_box {
				label		= "глубина от:";
				key			= "deep_from";
				edit_width	= 20;
				value		= "";
			}

			:edit_box {
				label		= "глубина до:";
				key			= "deep_to";
				edit_width	= 20;
				value		= "";
			}
			
			: popup_list {
				label		= "характеристика отбора:";
				key			= "otbor_char";
				edit_width	= 20;
				value		= "0";
			}
		}
	}

	: row {
		alignment = right;
		: button {
			label 		= "OK";
			key			= "accept";
			width 		= 15;
			fixed_width	= true;
			is_default 	= true;
		}

		: button {
			label 		= "ОТМЕНА";
			key			= "cancel";
			width 		= 15;
			fixed_width	= true;
		}
	}
}

GeoColDialog_mini: dialog {
	label		= "Geocol properties";

	:row {
		: boxed_column {
			label		= "Общие свойства";

//			:edit_box {
//				label		= "номер:";
//				key			= "number";
//				edit_width	= 30;
//				value		= "б/н";
//			}

			:edit_box {
				label		= "отметка устья:";
				key			= "u_label";
				edit_width	= 30;
				value		= "0.00";
			}

//			:edit_box {
//				label		= "дата проходки:";
//				key			= "date";
//				edit_width	= 30;
//				value		= "01.01.2004";
//			}

//			:edit_box {
//				label		= "глубина:";
//				key			= "deep";
//				edit_width	= 30;
//				value		= "0.00";
//			}

			:edit_box {
				label		= "масштаб:";
				key			= "scale";
				edit_width	= 30;
				value		= "1.00";
			}

//			:edit_box {
//				label		= "составил:";
//				key			= "creator";
//				edit_width	= 30;
//				value		= "Соломина Г. А.";
//			}

//			:edit_box {
//				label		= "проверил:";
//				key			= "checker";
//				edit_width	= 30;
//				value		= "Зубченко А. В.";
//			}

			:edit_box {
				label		= "вода появившаяся:";
				key			= "water_arr";
				edit_width	= 30;
				value		= "0.00";
			}

			:edit_box {
				label		= "вода установившаяся:";
				key			= "water_curr";
				edit_width	= 30;
				value		= "0.00";
			}
				
			: button {
				label 		= "настройки слоев";
				key			= "layers";
				width 		= 30;
				height		= 2;
				fixed_width	= true;
				alignment	= centered;
			}
		}
	}

	
	:row {	
			: button {
				label 		= "сохранить";
				key			= "save";
				width 		= 15;
				fixed_width	= true;
			}

			: button {
				label 		= "загрузить";
				key			= "restore";
				width 		= 15;
				fixed_width	= true;
			}
	}

	: row {
		alignment = right;
		: button {
			label 		= "OK";
			key			= "accept";
			width 		= 15;
			fixed_width	= true;
			is_default 	= true;
		}

		: button {
			label 		= "ОТМЕНА";
			key			= "cancel";
			width 		= 15;
			fixed_width	= true;
		}
	}

}