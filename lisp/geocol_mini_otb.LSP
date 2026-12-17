;;;----------------------------------------------------------------------
;;;	Этот модуль строит колонку на резрезе
;;;	Создан: 22.12.2003
;;;	Создатель - Абазян Арсен
;;;     Коцатель - Козлов Д.Б.
;;;	email - ars_s@tula.net
;;;	входные данные:
;;;----------------------------------------------------------------------


; эти массивы хранят значения элементов управления для слоев
(setq layer_list				(list "Слой #1" "Слой #2" "Слой #3" "Слой #4" "Слой #5" "Слой #6" "Слой #7" "Слой #8" "Слой #9" "Слой #10" "Слой #11" "Слой #12" "Слой #13" "Слой #14" "Слой #15" "Слой #16" "Слой #17" "Слой #18" "Слой #19" "Слой #20"))
(setq geocol_tmp_layer_active  	(list         0         0         0         0         0         0         0         0         0          0          0          0          0          0          0          0          0          0          0          0))
(setq geocol_tmp_layer_index	(list        ""        ""        ""        ""        ""        ""        ""        ""        ""         ""         ""         ""         ""         ""         ""         ""         ""         ""         ""         "")) 
(setq geocol_tmp_layer_power	(list       0.0       0.0       0.0       0.0       0.0       0.0       0.0       0.0       0.0        0.0        0.0        0.0        0.0        0.0        0.0        0.0        0.0        0.0        0.0        0.0))
(setq geocol_tmp_layer_char		(list        ""        ""        ""        ""        ""        ""        ""        ""        ""         ""         ""         ""         ""         ""         ""         ""         ""         ""         ""         ""))

(setq otbor_list				(list "Отбор #1" "Отбор #2" "Отбор #3" "Отбор #4" "Отбор #5" "Отбор #6" "Отбор #7" "Отбор #8" "Отбор #9" "Отбор #10" "Отбор #11" "Отбор #12" "Отбор #13" "Отбор #14" "Отбор #15" "Отбор #16" "Отбор #17" "Отбор #18" "Отбор #19" "Отбор #20"))
(setq geocol_tmp_otbor_active  	(list          0          0          0          0          0          0          0          0          0           0           0           0           0           0           0           0           0           0           0           0))
(setq geocol_tmp_otbor_from		(list        0.0        0.0        0.0        0.0        0.0        0.0        0.0        0.0        0.0         0.0         0.0         0.0         0.0         0.0         0.0         0.0         0.0         0.0         0.0         0.0))
(setq geocol_tmp_otbor_to		(list        0.0        0.0        0.0        0.0        0.0        0.0        0.0        0.0        0.0         0.0         0.0         0.0         0.0         0.0         0.0         0.0         0.0         0.0         0.0         0.0))
(setq geocol_tmp_otbor_type		(list          0          0          0          0          0          0          0          0          0           0           0           0           0           0           0           0           0           0           0           0))

(setq geocol_g_layer_active  	(list         0         0         0         0         0         0         0         0         0          0          0          0          0          0          0          0          0          0          0          0))
(setq geocol_g_layer_index		(list        ""        ""        ""        ""        ""        ""        ""        ""        ""         ""         ""         ""         ""         ""         ""         ""         ""         ""         ""         "")) 
(setq geocol_g_layer_power		(list       0.0       0.0       0.0       0.0       0.0       0.0       0.0       0.0       0.0        0.0        0.0        0.0        0.0        0.0        0.0        0.0        0.0        0.0        0.0        0.0))
(setq geocol_g_layer_char		(list        ""        ""        ""        ""        ""        ""        ""        ""        ""         ""         ""         ""         ""         ""         ""         ""         ""         ""         ""         ""))

(setq geocol_g_otbor_active  	(list          0          0          0          0          0          0          0          0          0           0           0           0           0           0           0           0           0           0           0           0))
(setq geocol_g_otbor_from		(list        0.0        0.0        0.0        0.0        0.0        0.0        0.0        0.0        0.0         0.0         0.0         0.0         0.0         0.0         0.0         0.0         0.0         0.0         0.0         0.0))
(setq geocol_g_otbor_to			(list        0.0        0.0        0.0        0.0        0.0        0.0        0.0        0.0        0.0         0.0         0.0         0.0         0.0         0.0         0.0         0.0         0.0         0.0         0.0         0.0))
(setq geocol_g_otbor_type		(list          0          0          0          0          0          0          0          0          0           0           0           0           0           0           0           0           0           0           0           0))

(setq type_list         		(list  "монолит"   "нарушение пород"  "отбор воды"))

(setq curr_layer 0)
(setq curr_otbor 0)

(setq geocol_tmp_col_number 			   "б/н")
(setq geocol_tmp_col_label  		           0)
(setq geocol_tmp_data	     		"01.01.2004")
(setq geocol_tmp_col_deep   	 	         0.0)
(setq geocol_tmp_scale			         	 1.0)
(setq geocol_tmp_creator 	    "Соломина Г. А.")
(setq geocol_tmp_checker	    "Зубченко А. В.")
(setq geocol_tmp_water_arr			 		 0.0)
(setq geocol_tmp_water_curr			 	 	 0.0)

(setq geocol_g_col_number				   "б/н")
(setq geocol_g_col_label  		           	   0)
(setq geocol_g_date	     			"01.01.2004")
(setq geocol_g_deep   	 	             	 0.0)
(setq geocol_g_scale			             1.0)
(setq geocol_g_creator 	    	"Соломина Г. А.")
(setq geocol_g_checker	    	"Зубченко А. В.")
(setq geocol_g_water_arr			         0.0)
(setq geocol_g_water_curr			         0.0)

; типы штриховок
(setq geocol_hatch_list     (list "Почвенно" "Насыпной" "Галечник"  "Песок" "Песчаник"  "Глина" "Суглинок"  "Супесь" "Известняк"     "Илы"    "Торф"    "Лесс"    "Золы"    "Гипс"  "Мергель"  "Гравий"  "Аргиллиты"  "Алевролиты"   "КаменнаяСоль"  "КаменныйУголь"     "Лед"  "Конгломераты"  "Сланцы"  "Доломиты"  "Каолиниты" "EMPTY"))
(setq geocol_hatch_pattern  (list "GTN-01"     "GTN-02"   "GTN-03" "GTN-04"   "GTN-05" "GTN-06"   "GTN-07"  "GTN-08"    "GTN-09"  "GTN-10"  "GTN-11"  "GTN-12"  "GTN-13"  "GTN-14"   "GTN-15"  "GTN-16"     "GTN-17"      "GTN-18"         "GTN-19"         "GTN-20"  "GTN-21"        "GTN-22"  "GTN-23"    "GTN-24"     "GTN-25" "GTN-00"))
(setq geocol_hatch_swatch   (list "0"               "0"        "0"      "0"        "0"      "0"        "0"       "0"         "0"       "0"       "0"       "0"       "0"       "0"        "0"       "0"          "0"           "0"              "0"              "0"       "0"             "0"       "0"         "0"          "0"      "0"))
(setq geocol_hatch_scale    (list   1                 1          1        1          1      0.5        0.2         1           1         1         1         1         1         1          1         1            1             1                1                1         1               1         1           1            1        1))
(setq geocol_hatch_angle    (list   0                 0          0        0          0        0          0         0           0         0         0         0         0         0          0         0            0             0                0                0         0               0         0           0            0        0))
(setq geocol_insert_list (list))
(setq geocol_inscount 80)
(setq default_path "C:\\")
(defun getDisks	(/ did outlst)
  (setq did 66)
  (setq outlst (list))
  (while (< did 90)
    (if	(/= nil (vl-directory-files (strcat (chr did) ":/") nil -1))
      (progn
	(setq outlst (append outlst (list (chr did))))
      )
    )
    (setq did (1+ did))
  )
  (setq Return outlst)
  Return
  )

(defun getFileOpenEd (/ filename)
	 (setq filename (getfiled "Колонка" default_path "txt" 4))
	 (if (/= filename nil)
	  	(progn 
  		(setq default_path filename)
		(setq UserClick T)
		(setq Result filename)
		
		)
	   Result
  	  )
)

(defun getFileOpen (/ dcl_id dialogLoaded fullPath fileName)
  
  (setq path "C:")
  (if (= -1 (setq dcl_id (load_dialog "fileopenex.dcl")))
    (progn
      (princ "\nERROR: Cannot load fileopen.dcl")
      (setq dialogLoaded nil)
    )
  )

  (if (and (not (new_dialog "sg_fileOpenDialog" dcl_id))
	   dialogLoaded
      )
    (progn
      (princ "\nERROR: Cannot show dialog sg_fileOpenDialog")
      (setq dialogShow nil)
    )
  )

  (setq dnames (getDisks))
  (start_list "disks")
  (add_list "A")
  (mapcar 'add_list dnames)
  (end_list)

  (start_list "Folder")
  (setq folders (vl-directory-files path nil -1))
  (mapcar 'add_list folders)
  (end_list)

  (start_list "Files")
  (setq files (vl-directory-files path nil 1))
  (mapcar 'add_list files)
  (end_list)

  (action_tile "cancel" "(done_dialog) (setq UserClick nil)")
  (action_tile "disks" "(changeDisk $value $reason)")
  (action_tile "Folder" "(changeFolder $value $reason)")
  (action_tile
    "Files"
    "(progn (setq fullPath (selectFile $value $reason)) )" 
  ) 
  (action_tile
    "accept"
    "(progn (setq fullPath (get_tile \"full_name\")) (done_dialog) (setq UserClick T))"
  )
  (action_tile
	"file_name"
	"(set_tile \"full_name\" (strcat path \"/\"(get_tile \"file_name\")))"
  )

  (start_dialog)
  (unload_dialog dcl_id)
  (if UserClick
    (setq Result fullPath)
  )
)

;;;
;;;
;;;
(defun selectFile (val why)
  (if (= why 4)
    (progn
      (setq fullPath (strcat (strcat path "/") (nth (atoi val) files)))
      (set_tile "file_name" (nth (atoi val) files))
	  (set_tile "full_name" fullPath)
    )
  )
  (setq Result fullPath)
  Result
)

;;;
;;;	Изменяет текущий каталог. Обновляет панели в диалоговом окне.
;;;
(defun changeFolder (val why)
  (if (= why 4)
    (progn
      (setq oldpath path)
      (setq path (strcat (strcat path "/") (nth (atoi val) folders)))
      (start_list "Folder")
      (setq folders (vl-directory-files path nil -1))
      (mapcar 'add_list folders)
      (end_list)
      (start_list "Files")
      (setq files (vl-directory-files path nil 1))
      (mapcar 'add_list files)
      (end_list)
	  (setq fullPath (strcat path "/" (get_tile "file_name")))
	  (set_tile "full_name" fullPath)
    )
  )
)

;;;
;;;	Изменяет текущий диск. Обновляет панели....
;;;
(defun changeDisk (val why)
  (if (= why 1)
    (progn
      (setq disk (nth (1- (atoi val)) dnames))
      (setq path (strcat disk ":"))
      (start_list "Folder")
      (setq folders (vl-directory-files path nil -1))
      (mapcar 'add_list folders)
      (end_list)
      (start_list "Files")
      (setq files (vl-directory-files path nil 1))
      (mapcar 'add_list files)
      (end_list)
	  (setq fullPath (strcat path "/" (get_tile "file_name")))
	  (set_tile "full_name" fullPath)
    )
  )
)

(defun AcceptLayerOtborDialog ()
	
    (setq geocol_g_layer_active geocol_tmp_layer_active )
    (setq geocol_g_layer_index  geocol_tmp_layer_index  )
  	(setq geocol_g_layer_power  geocol_tmp_layer_power  )
  	(setq geocol_g_layer_char   geocol_tmp_layer_char   )
    (setq geocol_g_otbor_active geocol_tmp_otbor_active )
    (setq geocol_g_otbor_from   geocol_tmp_otbor_from   )
  	(setq geocol_g_otbor_to     geocol_tmp_otbor_to     )
  	(setq geocol_g_otbor_type   geocol_tmp_otbor_type   )
  	
)

(defun UpdateLayerPart ( isSave )

  	
	(setq cl  (get_tile "curr_layer"))
	(setq cl1 (atoi cl))  	
	
  	(if (= isSave 1) 
		(progn 
  			
  			; изменяем лист слоев
  			(setq lst1 (list))
			(setq lst2 (list))
  			(setq lst3 (list))
  			(setq lst4 (list))
  			
  			(setq i 0)
  			(repeat 20
				(if (= i curr_layer)
	    	
	   	    		(progn
	    	    		(setq lst1 (append lst1 (list (atoi (get_tile "layer_enable")))))
	     	    		(setq lst2 (append lst2 (list (get_tile "index"))))
	     	    		(setq lst3 (append lst3 (list (atof (get_tile "power")))))
	      	    		(setq lst4 (append lst4 (list (get_tile "char"))))
	    			)		
	    			(progn
    	        		(setq lst1 (append lst1 (list (nth i geocol_tmp_layer_active))))
	      	      		(setq lst2 (append lst2 (list (nth i geocol_tmp_layer_index))))
	              		(setq lst3 (append lst3 (list (nth i geocol_tmp_layer_power))))
	              		(setq lst4 (append lst4 (list (nth i geocol_tmp_layer_char))))
	            	)			
	        	)
	        	(setq i (+ i 1))
	    	)
  		
		    (setq geocol_tmp_layer_active lst1)
  			(setq geocol_tmp_layer_index  lst2)
  			(setq geocol_tmp_layer_power  lst3)
  			(setq geocol_tmp_layer_char   lst4)
  		)
	)
	
	(set_tile "layer_enable"   	(itoa (nth cl1 geocol_tmp_layer_active)))
  	(set_tile "index" 			(nth cl1 geocol_tmp_layer_index))
  	(set_tile "power" 			(rtos (nth cl1 geocol_tmp_layer_power)))
  	(set_tile "char" 			(nth cl1 geocol_tmp_layer_char)) 
	
	(if (= (nth cl1 geocol_tmp_layer_active) 0)
	 	; если слой неактивен
	  	(progn
			(mode_tile "index" 1)
	    	(mode_tile "power" 1)
	    	(mode_tile "char"  1)
	    )

	  	; если все активно
	  	(progn
			(mode_tile "index" 0)
	    	(mode_tile "power" 0)
	    	(mode_tile "char"  0)
		)
	)	
    
	(setq curr_layer cl1)
)

(defun UpdateOtborPart ( isSave )

	(setq cl  (get_tile "curr_otbor"))
	(setq cl1 (atoi cl))  	

  	(if (= isSave 1) 
		(progn 
  			
  			; изменяем лист отборов
  			(setq lst1 (list))
			(setq lst2 (list))
  			(setq lst3 (list))
  			(setq lst4 (list))
  			
  			(setq i 0)
  			(repeat 20
				(if (= i curr_otbor)
	    	   		(progn
	    	    		(setq lst1 (append lst1 (list (atoi (get_tile "otbor_enable")))))
	     	    		(setq lst2 (append lst2 (list (atof (get_tile "deep_from")))))
	     	    		(setq lst3 (append lst3 (list (atof (get_tile "deep_to")))))
	      	    		(setq lst4 (append lst4 (list (atoi (get_tile "otbor_char")))))
	    			)		
	    			(progn
    	        		(setq lst1 (append lst1 (list (nth i geocol_tmp_otbor_active))))
	      	      		(setq lst2 (append lst2 (list (nth i geocol_tmp_otbor_from))))
	              		(setq lst3 (append lst3 (list (nth i geocol_tmp_otbor_to))))
	              		(setq lst4 (append lst4 (list (nth i geocol_tmp_otbor_type))))
	            	)			
	        	)
	        	(setq i (+ i 1))
	    	)
  		
		    (setq geocol_tmp_otbor_active lst1)
  			(setq geocol_tmp_otbor_from   lst2)
  			(setq geocol_tmp_otbor_to     lst3)
  			(setq geocol_tmp_otbor_type   lst4)
  		)
	)
		
  	(set_tile "otbor_enable"   	    (itoa (nth cl1 geocol_tmp_otbor_active)))
  	(set_tile "deep_from" 			(rtos (nth cl1 geocol_tmp_otbor_from)))
  	(set_tile "deep_to" 			(rtos (nth cl1 geocol_tmp_otbor_to)))
  	(set_tile "otbor_char" 		    (itoa (nth cl1 geocol_tmp_otbor_type))) 
	
  	(if (= (nth cl1 geocol_tmp_otbor_active) 0)
	 	; если слой неактивен
	  	(progn
			(mode_tile "deep_from" 	1)
	    	(mode_tile "deep_to" 	1)
	    	(mode_tile "otbor_char"	1)
	    )

	  	; если все активно
	  	(progn
			(mode_tile "deep_from" 	0)
	    	(mode_tile "deep_to" 	0)
	    	(mode_tile "otbor_char" 0)
		)
	)	

  	(setq curr_otbor cl1)
)


(defun ViewLayerOtborDialog ()

  ; создать новое диалоговое окно
	(if (and dialogLoaded (not (new_dialog "GeoColLayerOtborDialog" dcl_id)))
    	(progn
    		(princ "\nERROR: Cannot show dialog GeoColLayerOtborDialog")
      		(setq dialogShow nil)
    	)
  	)
  
  	(setq geocol_tmp_layer_active geocol_g_layer_active)
  	(setq geocol_tmp_layer_index  geocol_g_layer_index)
  	(setq geocol_tmp_layer_power  geocol_g_layer_power)
	(setq geocol_tmp_layer_char   geocol_g_layer_char)

  	(setq geocol_tmp_otbor_active geocol_g_otbor_active)
  	(setq geocol_tmp_otbor_from   geocol_g_otbor_from)
  	(setq geocol_tmp_otbor_to     geocol_g_otbor_to)
  	(setq geocol_tmp_otbor_type   geocol_g_otbor_type)
    
  	(start_list "curr_layer")
  		(mapcar 'add_list layer_list)
  	(end_list)

  	(start_list "curr_otbor")
  		(mapcar 'add_list otbor_list)
  	(end_list)

	(start_list "otbor_char")
  		(mapcar 'add_list type_list)
  	(end_list)

	
  	(set_tile "curr_layer"  (itoa curr_layer))
  	(set_tile "curr_otbor"  (itoa curr_otbor))
	  
  	(action_tile
		"cancel"
		"(done_dialog) (setq UserClick nil)"
	)

  	(action_tile
		"curr_layer"
		"(UpdateLayerPart 1)"
  	)

  	(action_tile
		"layer_enable"
		"(UpdateLayerPart 1)"
  	)

    (action_tile
		"curr_otbor"
		"(UpdateOtborPart 1)"
  	)

    (action_tile
		"otbor_enable"
		"(UpdateOtborPart 1)"
  	)

    (action_tile
		"otbor_char"
		"(UpdateOtborPart 1)"
  	)
  	
  	(action_tile
		"accept"
		"(UpdateLayerPart 1) (UpdateOtborPart 1) (AcceptLayerOtborDialog) (done_dialog) (setq UserClick T)"
  	)
	
  	(UpdateLayerPart 0)
    (UpdateOtborPart 0)

    (start_dialog)
)

(defun AcceptPropDialog ()

;	(setq geocol_g_col_number 		(get_tile "number"))
  	(setq geocol_g_col_label		(atof (get_tile "u_label")))
;  	(setq geocol_g_date				(get_tile "date"))
;	(setq geocol_g_deep				(atof (get_tile "deep")))
    (setq geocol_g_scale			(atof (get_tile "scale")))
 ; 	(setq geocol_g_creator			(get_tile "creator"))
  ;	(setq geocol_g_checker			(get_tile "checker"))
  	(setq geocol_g_water_arr		(atof (get_tile "water_arr")))
  	(setq geocol_g_water_curr  	(atof (get_tile "water_curr")))
  	
)

(defun SetPropDialog ()

;	(set_tile "number"    	           geocol_g_col_number)
  	(set_tile "u_label"    	     (rtos geocol_g_col_label))
 ; 	(set_tile "date" 	            		 geocol_g_date)
;	(set_tile "deep" 	    		  (rtos geocol_g_deep))
  	(set_tile "scale"      		     (rtos geocol_g_scale))
 ; 	(set_tile "creator" 	              geocol_g_creator)
  ;	(set_tile "checker" 	   	          geocol_g_checker)
	(set_tile "water_arr"        (rtos geocol_g_water_arr))
  	(set_tile "water_curr"    (rtos geocol_g_water_curr))
  
)

(defun C:GEOCOLM ( / geocol_drawing_x1 geocol_drawing_y1 unit
				 	geocol_table_height geocol_table_width
				 	geocol_table_cap_height
				 	geocol_table_x0
				 	geocol_table_y0
				 	geocol_table_x1
				 	geocol_table_y1

					geocol_param_cmdecho
				 	geocol_param_osnap
				 	auto_i
				 	auto_last_layer
				 	auto_last_deep
				 	auto_hatch
				 	auto_deep
		                        draw_point
		                        
				 	
				)
	(setq old_dimzin (getvar "DIMZIN"))
        (setvar "DIMZIN" 0)
	
	; загрузить диалоги в память
  	(setq dialogLoaded T)
  	(if (= -1 (setq dcl_id (load_dialog "geocol_mini.dcl")))
    	(progn
      		(princ "\nERROR: Cannot load geocol_mini.dcl")
      		(setq dialogLoaded nil)
    	) 
  	)

	; создать новое диалоговое окно
  	(if (and dialogLoaded (not (new_dialog "GeoColDialog_mini" dcl_id)))
    	(progn
        	(princ "\nERROR: Cannot show dialog GeoColDialog")
      		(setq dialogShow nil)
    	)
  	)

  	; инициализируем значения диалогового окна
  	(action_tile
		"layers"
		"(ViewLayerOtborDialog)"
  	)

  	; для диалога загрузить сохранить
  	(action_tile
		"restore"
		"(LoadFile (getFileOpenEd)) (SetPropDialog)"
  	)

  	; для диалога загрузить сохранить
  	(action_tile
		"save"
		"(AcceptPropDialog) (SaveFile (getFileOpenEd ))"
  	)

  	(action_tile
		"accept"
		"(AcceptPropDialog) (done_dialog) (setq UserClick T)"
	)
  
  	(action_tile
		"cancel"
		"(done_dialog) (setq UserClick nil)"
  	)

	(SetPropDialog )

  	(start_dialog)
	(unload_dialog dcl_id)

  	(if (= UserClick T)
  		(progn
                        (initget (+ 1 8 32 128))
		        (setq draw_point (getpoint "точка вставки") )
		        (setq geocol_inscount (rtos (getvar "CDATE") 2 8) )
		        (setq geocol_table_x0 (car draw_point) )
		        (setq geocol_insert_list (list))
                        (setq geocol_table_y1 (cadr draw_point) )
		        (setq geocol_param_cmdecho (GetDrawingParams "cmdecho"))
		  	(SetDrawingParams "cmdecho" 0)
		  	(SetLineParams "ByLayer")															; установка значения линии
			(setq geocol_unit 10)																; длина одной единицы 10 мм
			(setq geocol_table_height (CalcTableHeight geocol_unit geocol_g_scale))				; считаем высоту таблицы без шапки
		        (setq geocol_table_cap_height 0)
			(setq geocol_table_width (+ 165 10))
		 	(setq geocol_drawing_x1 297)														; ширина чертежа
		  	(setq geocol_drawing_y1 (+ geocol_table_height geocol_table_cap_height 20 20 55))	; высота чертежа
			(setq geocol_table_x1 (+ geocol_table_x0 175))
		        (setq geocol_table_y0 (- geocol_table_y1 geocol_table_height geocol_table_cap_height))
                  	; цикл по числу слоев
			(setq auto_last_layer -1)
		  	(setq auto_last_deep 0)
			(setq auto_deep 0)
		  	(setq auto_i 0)
                        (DrawLine (- geocol_table_x0 1.5 ) (- geocol_table_y1 geocol_table_cap_height) (+ geocol_table_x0 1.5 ) (- geocol_table_y1 geocol_table_cap_height) "ByLayer")
		        (setq geocol_insert_list (append geocol_insert_list ( list (entlast) )))
			(DrawLine (- geocol_table_x0 1.5 )  geocol_table_y0 (+ geocol_table_x0 1.5 )  geocol_table_y0  "ByLayer")
		        (setq geocol_insert_list (append geocol_insert_list ( list (entlast) )))
                        (DrawLine (- geocol_table_x0 1.5 )  (- geocol_table_y1 geocol_table_cap_height) (- geocol_table_x0 1.5 )  geocol_table_y0  "ByLayer")
		        (setq geocol_insert_list (append geocol_insert_list ( list (entlast) )))
			(DrawLine (+ geocol_table_x0 1.5 )  (- geocol_table_y1 geocol_table_cap_height) (+ geocol_table_x0 1.5 )  geocol_table_y0  "ByLayer")
		        (setq geocol_insert_list (append geocol_insert_list ( list (entlast) )))
		        (repeat 20
                     
			  (if (= (nth auto_i geocol_g_layer_active) 1) ; необходимо нарисовать слой
					(progn
					  	(DrawLine
						 	(- geocol_table_x0 1.5 )
							(- geocol_table_y1 geocol_table_cap_height (* (/ (+ auto_deep (nth auto_i geocol_g_layer_power)) geocol_g_scale) geocol_unit ))
							(+ geocol_table_x0 1.5)
							(- geocol_table_y1 geocol_table_cap_height (* (/ (+ auto_deep (nth auto_i geocol_g_layer_power)) geocol_g_scale) geocol_unit ))
							"ByLayer"
						 )
					         (setq geocol_insert_list (append geocol_insert_list ( list (entlast) )))
					   	 (DrawText
							(rtos (+ auto_deep (nth auto_i geocol_g_layer_power)) 2 2)
							(- geocol_table_x0 2.5)
							(- (- geocol_table_y1 geocol_table_cap_height (* (/ (+ auto_deep (nth auto_i geocol_g_layer_power)) geocol_g_scale ) geocol_unit )) 0.5 )
							"TR" 1.5 0
						 )
					         (setq geocol_insert_list (append geocol_insert_list ( list (entlast) )))

					
						(DrawText
						  	(rtos (- geocol_g_col_label (nth auto_i geocol_g_layer_power) auto_deep ) 2 2)
							(+ geocol_table_x0 2.5)
							(- (- geocol_table_y1 geocol_table_cap_height (* (/ (+ auto_deep (nth auto_i geocol_g_layer_power)) geocol_g_scale ) geocol_unit )) 0.5 )
							"TL" 1.5 0
						 )
                                                 (setq geocol_insert_list (append geocol_insert_list ( list (entlast) )))
                				 (setq auto_last_layer auto_i)
 					  	 (setq auto_deep (+ auto_deep (nth auto_i geocol_g_layer_power)))
					);progn
				);if
			  (setq auto_i (+ auto_i 1))  
			);repeat

;отборы
		        (setq auto_i 0)
		  	(repeat 20
				(if (= (nth auto_i geocol_g_otbor_active) 1)
					(progn

					  	; рисуем монолит
					   (if (= (nth auto_i geocol_g_otbor_type) 0)
					            (progn (draw_otbor_sign (+ geocol_table_x0 4.0) (- geocol_table_y1 geocol_table_cap_height (*(/(/ (+ (nth auto_i geocol_g_otbor_from) (nth auto_i geocol_g_otbor_to)) 2)geocol_g_scale)geocol_unit)))
							  (DrawText
                                                                   (strcat (rtos (nth auto_i geocol_g_otbor_from) 2 2) "-" (rtos (nth auto_i geocol_g_otbor_to) 2 2))   
                                                                   (+ geocol_table_x0 6.0)
								   (- geocol_table_y1 geocol_table_cap_height (*(/(/ (+ (nth auto_i geocol_g_otbor_from) (nth auto_i geocol_g_otbor_to)) 2)geocol_g_scale)geocol_unit))
								   "ML"
								   1.5
								   0
							  )	
							);progn
					     );if
 
						  			; рисуем разрушение пород
					  (if (= (nth auto_i geocol_g_otbor_type) 1)
					      (progn
						    (DrawText
                                                         (rtos (nth auto_i geocol_g_otbor_from) 2 2)   
                                                         (+ geocol_table_x0 6.0)
						         (- geocol_table_y1 geocol_table_cap_height (*(/  (nth auto_i geocol_g_otbor_from) geocol_g_scale)geocol_unit)) 
						         "ML"
						         1.5
						         0
						     )
                                                     (draw_distort_sign
						         (+ geocol_table_x0 3.7)
						         (- geocol_table_y1 geocol_table_cap_height (*(/  (nth auto_i geocol_g_otbor_from) geocol_g_scale)geocol_unit)) 
						     ) 
                                                 );progn
					 );if
					
											
					     ; отбор воды
					  (if (= (nth auto_i geocol_g_otbor_type) 2)
					      (progn
                                                     (DrawText
                                                             (rtos (nth auto_i geocol_g_otbor_from) 2 2)   
                                                             (+ geocol_table_x0 6.0)
							     (- geocol_table_y1 geocol_table_cap_height (*(/  (nth auto_i geocol_g_otbor_from) geocol_g_scale)geocol_unit)) 
							     "ML"
							     1.5
							     0
						      )
                                                      (DrawCircle
						            (+ geocol_table_x0 3.7)
						            (- geocol_table_y1 geocol_table_cap_height (*(/  (nth auto_i geocol_g_otbor_from) geocol_g_scale)geocol_unit))
							      1
						      )
						);progn
					    );if
						
					 );progn

					  	
					);if
				(setq auto_i (+ auto_i 1))
			)

	             
		  	(SetDrawingParams "cmdecho" geocol_param_cmd_echo)
		        (setvar "DIMZIN" old_dimzin)
		  
		); progn
	); if user click = T
)

(defun DrawNormalTriangle ( pX0 pY0 pgX0 pgY0 pgWidth)

	; -
  	(DrawLine (- pX0 1) (- pY0 1) (+ pX0 1) (- pY0 1) "ByLayer")
	; /
  	(DrawLine (+ pX0 1) (- pY0 1) pX0 (+ pY0 1) "ByLayer")
	; \
  	(DrawLine (- pX0 1) (- pY0 1) pX0 (+ pY0 1) "ByLayer")

  	(HatchRegion pX0 pY0 "S" 1.0 0.0)
)

(defun DrawInverseTriangle ( pX0 pY0 pgX0 pgY0 pgWidth)

	; -
  	(DrawLine (- pX0 1) (+ pY0 1) (+ pX0 1) (+ pY0 1) "ByLayer")
	; /
  	(DrawLine (+ pX0 1) (+ pY0 1) pX0 (- pY0 1) "ByLayer")
	; \
  	(DrawLine (- pX0 1) (+ pY0 1) pX0 (- pY0 1) "ByLayer")

  	(HatchRegion pX0 pY0 "S" 1.0 0.0)
)

(defun GetHatchByName (pHatchName / hn hn1 hindex index space_found a alert_text)

  	(setq hn (vl-string->list pHatchName))
	
  	; выбираем первое слово
  	(setq hn1 (list ))
	(setq index 0)
	(setq space_found 0)
	
	(repeat (length hn)
		(if (and (/= (nth index hn ) 32) (/= (nth index hn ) 45) (/= (nth index hn ) 44) (= space_found 0))
		  (progn
                    (setq hn1 (append hn1 (list (nth index hn)) ))
		  )

		  (progn 
		    (setq space_found 1)
		  )
		  
		)
		(setq index (+ index 1))
	)
	
	(setq hn1 (vl-list->string hn1))
	;(print (list pHatchName "->" hn1))		
		
  	; теперь в hn1 - первое слово
	(setq index 0)
	(setq hindex 25)
  	(repeat 25
		(if (= hn1 (nth index geocol_hatch_list))
			(setq hindex index)
		)
		(setq index (+ index 1))
	)

  	(if (= hindex 25)
	   (progn
	     (alert "Ошибка: неправильно указана характеристика породы")
	     (alert pHatchName)
	   )
	)

	(setq hindex hindex)
 )

(defun DrawDimensionLine (pX0 pY0 pWidth pWidth1 pScale pHeight pgX0 pgY0 pgWidth / auto_i auto_dim_size auto_unit_height auto_dim auto_must_hatch)

	(setq auto_unit_height (/ 10 pScale))
	(setq auto_dim pScale)

  	(DrawLine (+ pX0 pWidth) pY0 (+ pX0 pWidth) (- pY0 (* pHeight auto_unit_height)) "ByLayer")
  	
	(setq auto_i 0)
	(setq auto_must_hatch nil)
  	(repeat (fix (+ (/ pHeight pScale) 0.5))

		; рисуем деление
		
	  	(if (< (* pScale (+ auto_i 1)) pHeight)
			(progn 
			  	(if auto_must_hatch
					(HatchRect pX0 (- pY0 (* 10 auto_i)) (+ pX0 pWidth) (- pY0 (* 10 (+ auto_i 1))) "S" 1.0 0 pgX0 pgY0 pgWidth)
				)
			  				
				(DrawMultiText (rtos auto_dim 2 2) (+ pX0 pWidth 2 ) (- pY0 10 (* 10 auto_i)) "BL" 2 pWidth1 0)
						
			)
		  	(progn 
				(if auto_must_hatch
					(HatchRect pX0 (- pY0 (* 10 auto_i )) (+ pX0 pWidth) (- pY0 (* pHeight auto_unit_height))  "S" 1.0 0 pgX0 pgY0 pgWidth)
				)
			  	
				(DrawMultiText (rtos pHeight 2 2) (+ pX0 pWidth 2 ) (+ (- pY0 (* pHeight auto_unit_height)) 0.5) "BL" 2 pWidth1 0)
			  	
			)
		)
	  	
	  	(setq auto_i (+ auto_i 1))
	  	(if auto_must_hatch
			(setq auto_must_hatch nil)
		  	(setq auto_must_hatch T)
		  	
		)
	  	(setq auto_dim (+ auto_dim pScale))	
	)
  
)

(defun HatchRegion (pX0 pY0 pHatchName pHatchScale pHatchAngle / auto_p0)

  	(command "_bhatch")
    	(setq auto_p0 (list pX0 pY0 ))
      	(command "_P")
		(print pHatchName)	
  		(command pHatchName)
  		(if (/= pHatchName "_S")
			(progn 
      			(command pHatchScale)
      	  		(command pHatchAngle)
        	)
      	)
      	(command auto_p0)
    (command "")
)

(defun HatchRect (pX0 pY0 pX1 pY1 pHatchName pHatchScale pHatchAngle pgX0 pgY0 pgWidth)

	(if (and (/= pY1 pY0) (/= pX1 pX0))
    	(progn 

	  		(ZoomCenterRegion (+ pX0 (/ (- pX1 pX0) 2)) (+ pY0 (/ (- pY1 pY0) 2)) (- pX1 pX0))
			(DrawRect pX0 pY0 pX1 pY1)
	  		(HatchRegion (+ pX0 (/ (- pX1 pX0) 2)) (+ pY0 (/ (- pY1 pY0) 2)) pHatchName pHatchScale pHatchAngle)
   			(ZoomCenterRegion pgX0 pgY0 pgWidth)
  		)
	)
)

;|(defun DrawText ( pText pX0 pY0 pJustify pHeight pAngle / auto_p0)

	(setq auto_p0 (list pX0 pY0))

  	(command "text")
		(command "J" pJustify)
  		(command auto_p0)
		(command pHeight)
  		(command pAngle)
  		(command pText)
  	(command "")

)|;
(defun DrawText ( pText pX0 pY0 pJustify pHeight pAngle / auto_p0 72group 73group 40height 50angle )

	;(setq auto_p0 (list pX0 pY0))
        (setq 50angle (cons '50 (/ (* pAngle pi) 180)))
        (setq 40height(cons '40 pHeight))
        (if (= pJustify "TL")(progn (setq 72group (cons '72 0) ) (setq 73group (cons '73 3))))
        (if (= pJustify "ML")(progn (setq 72group (cons '72 0) ) (setq 73group (cons '73 2))))
        (if (= pJustify "BL")(progn (setq 72group (cons '72 0) ) (setq 73group (cons '73 1))))
        (if (= pJustify "L")(progn (setq 72group (cons '72 0) ) (setq 73group (cons '73 0))))

        (if (= pJustify "TC")(progn (setq 72group (cons '72 1) ) (setq 73group (cons '73 3))))
        (if (= pJustify "MC")(progn (setq 72group (cons '72 1) ) (setq 73group (cons '73 2))))
        (if (= pJustify "BC")(progn (setq 72group (cons '72 1) ) (setq 73group (cons '73 1))))
        (if (= pJustify "C")(progn (setq 72group (cons '72 1) ) (setq 73group (cons '73 0))))

        (if (= pJustify "TR")(progn (setq 72group (cons '72 2) ) (setq 73group (cons '73 3))))
        (if (= pJustify "MR")(progn (setq 72group (cons '72 2) ) (setq 73group (cons '73 2))))
        (if (= pJustify "BR")(progn (setq 72group (cons '72 2) ) (setq 73group (cons '73 1))))
        (if (= pJustify "R")(progn (setq 72group (cons '72 2) ) (setq 73group (cons '73 0))))

        (if (= pJustify "A")(progn (setq 72group (cons '72 3) ) (setq 73group (cons '73 0))))
        (if (= pJustify "M")(progn (setq 72group (cons '72 4) ) (setq 73group (cons '73 0))))
        (if (= pJustify "F")(progn (setq 72group (cons '72 5) ) (setq 73group (cons '73 0)))) 

        (entmake (list
                    '(0 . "TEXT")
		     (list 10 pX0 pY0 )
                     40height
		     (cons '1 pText)
		     (list 11 pX0 pY0 )
		     50angle
		     72group
		     73group
                     
		   )) 
        

)

(defun DrawMultiText  (pText pX0 pY0 pJustify pHeight pWidth pAngle / auto_p0)

	(setq auto_p0 (list pX0 pY0))
  	(command "_mtext")
  		(command auto_p0)
  		(command "_R" pAngle)
  		(command "_H" pHeight)
  		(command "_J" pJustify)
  		(command "_W" pWidth)
  		(command pText)
  	(command "")
)

;|(defun DrawLine ( pX0  pY0 pX1 pY1 pLineType / auto_p0 auto_prev_line_type)

  	(SetLineParams pLineType)

	(command "_line")
  		(setq auto_p0 (list pX0 pY0))
		(command auto_p0)
  		(setq auto_p0 (list pX1 pY1))
		(command auto_p0)
 	(command "")

  	(SetLineParams "ByLayer")
)|;

(defun DrawLine ( pX0  pY0 pX1 pY1 pLineType / auto_p0 auto_prev_line_type)
 
  

     ( entmake (list '(0 . "LINE" ) (list 10 pX0 pY0) (list 11 pX1 pY1) ) ) 
  	
)

(defun DrawCircle ( pX0  pY0 radius / auto_p0 auto_prev_line_type)
 
  

     ( entmake (list '(0 . "CIRCLE" ) (list 10 pX0 pY0) (cons 40 radius) ) ) 
  	
)

; получить парамтеры чертежа
(defun GetDrawingParams (pName / auto_return)

  	(setq auto_return (getvar pName))
  
)

; устанавливает переменные чертежа
(defun SetDrawingParams (pName pValue)

  	(command "_setvar")
	(command pName)
  	(command pValue)
  	
)

; рисует прямоугольник без заполнения
(defun DrawRect (pX0 pY0 pX1 pY1 / auto_p0)

	(command "_rectang")
 		(setq auto_p0 (list pX0 pY0))
  		(command auto_p0)
  		(setq auto_p0 (list pX1 pY1))
  		(command auto_p0)
  	(command "")

)

; центрирование региона
(defun ZoomCenterRegion ( pX1 pY1 pWidth / auto_p0)

  	(command "_zoom")
	(command "_C")
  	(setq auto_p0 (list pX1 pY1))
	(command auto_p0)
  	(command pWidth)
  	(command "")
)

; считает длину таблицы
(defun CalcTableHeight ( pUnit pScale / tabh layeri)

	(setq tabh 0.0)
  	(setq layeri 0)
  
	(repeat 20
		(if (= (nth layeri geocol_g_layer_active) 1)
			(progn 
	    		(setq tabh (+ tabh (* pUnit (/ (nth layeri geocol_g_layer_power) pScale) )))
	  		)
		)
		(setq layeri (+ layeri 1))
	)

  	(setq tabh tabh)
)

(defun SetLineParams ( LineType )

  	(command "_linetype")
  	(command "_S")
  	(command LineType)
  	(command "")

)

(defun ReadValue (vs is_float / value)

  (setq value (list))
  
  ; находим = ...
  (setq value (member (ascii "=") vs))  
  ; удаляем 2 элемента =' '
  (setq value (cdr value))
  (setq value (cdr value))
  (setq value (vl-list->string value))
  (if (= is_float 1) (setq value (atof value)) (setq value (atoi value)))
  (print (type value))

  (setq value value)
)

(defun ReadString (vs / value)

  (setq value (list))
  
  ; находим " ...
  (setq value (member (ascii "\"") vs))  
  ; удаляем 2 элемента =' '
  (setq value (cdr value))
  (setq value (reverse value))
  (setq value (cdr value))
  (setq value (reverse value))
  (setq value (vl-list->string value))
  (print (type value))

  (setq value value)  
)


(defun LoadFile (FileName)

  	(if UserClick
    	(progn 
  			; открываем файл для чтения
  			(setq FileDesc (open FileName "r"))

  			; читаем [Паспорт скважины 1.00]
  			(setq FileLine (read-line FileDesc))
  			(print FileLine)

  			; читаем ' '
  			(setq FileLine (read-line FileDesc))
  			(print FileLine)

  			; читаем [свойства]
  			(setq FileLine (read-line FileDesc))
  			(print FileLine)
  
  			; читаем номер
  			(setq FileLine (read-line FileDesc))
  			(setq vs (vl-string->list FileLine))
  			(print FileLine)
		    (setq geocol_g_col_number (ReadString vs))
  
			; читаем отметку
  			(setq FileLine (read-line FileDesc))
  			(setq vs (vl-string->list FileLine))
  			(print FileLine)
  			(setq geocol_g_col_label (ReadValue vs 1))

		  	; читаем дату
  			(setq FileLine (read-line FileDesc))
  			(setq vs (vl-string->list FileLine))
  			(print FileLine)
  			(setq geocol_g_date (ReadString vs))

		  	; читаем глубину
  			(setq FileLine (read-line FileDesc))
  			(setq vs (vl-string->list FileLine))
  			(print FileLine)
  			(setq geocol_g_deep (ReadValue vs 1))

		  	; читаем масштаб
  			(setq FileLine (read-line FileDesc))
  			(setq vs (vl-string->list FileLine))
  			(print FileLine)
  			(setq geocol_g_scale (ReadValue vs 1))

		  	; читаем составил
  			(setq FileLine (read-line FileDesc))
  			(setq vs (vl-string->list FileLine))
  			(print FileLine)
  			(setq geocol_g_creator (ReadString vs))

		  	; читаем проверил
  			(setq FileLine (read-line FileDesc))
  			(setq vs (vl-string->list FileLine))
  			(print FileLine)
  			(setq geocol_g_checker (ReadString vs))

		  	; читаем отметка появления воды
  			(setq FileLine (read-line FileDesc))
  			(setq vs (vl-string->list FileLine))
  			(print FileLine)
  			(setq geocol_g_water_arr (ReadValue vs 1))

		  	; читаем отметка установления воды
  			(setq FileLine (read-line FileDesc))
  			(setq vs (vl-string->list FileLine))
  			(print FileLine)
  			(setq geocol_g_water_curr (ReadValue vs 1))


		  	; читаем ' '
  			(setq FileLine (read-line FileDesc))
  			(print FileLine)

  			; читаем [слои]
  			(setq FileLine (read-line FileDesc))
  			(print FileLine)
  
  			(setq lst1 (list ))
  			(setq lst2 (list ))
  			(setq lst3 (list ))
  			(setq lst4 (list ))
  
  			; повторяем 20 раз
  			(setq i 0)
  			(repeat 20
     			; читаем <слойi>
     			(setq FileLine (read-line FileDesc))
     			(print FileLine)

     			; читаем активен
     			(setq FileLine (read-line FileDesc))
     			(print FileLine)
     			(setq vs (vl-string->list FileLine))
     			(setq lst1 (append lst1 (list (ReadValue vs 0))))
    
     			; читаем стратиграфический индекс
     			(setq FileLine (read-line FileDesc))
     			(setq vs (vl-string->list FileLine))
     			(print FileLine)
     			(setq lst2 (append lst2 (list (ReadString vs))))

     			; читаем мощность слоя
     			(setq FileLine (read-line FileDesc))
     			(print FileLine)
     			(setq vs (vl-string->list FileLine))
     			(setq lst3 (append lst3 (list (ReadValue vs 1))))

     			; читаем характерискиту пород
     			(setq FileLine (read-line FileDesc))
     			(print FileLine)
     			(setq vs (vl-string->list FileLine))
     			(setq lst4 (append lst4 (list (ReadString vs))))
			)

  			(setq geocol_g_layer_active lst1)
  			(setq geocol_g_layer_index  lst2)
  			(setq geocol_g_layer_power  lst3)
  			(setq geocol_g_layer_char   lst4)
  			
  
 			; пропустить ' '
  			(setq FileLine (read-line FileDesc))

  			; пропустить [отбор]
  			(setq FileLine (read-line FileDesc))

  			(setq lst1 (list ))
  			(setq lst2 (list ))
  			(setq lst3 (list ))
  			(setq lst4 (list ))
  
  			(setq i 0)
  			(repeat 20
     			; читаем <отборi>
     				(setq FileLine (read-line FileDesc))
     				(print FileLine)

     			; читаем активен
     			(setq FileLine (read-line FileDesc))
     			(print FileLine)
     			(setq vs (vl-string->list FileLine))
     			(setq lst1 (append lst1 (list (ReadValue vs 0))))
     			     
 				; читаем от
			  	(setq FileLine (read-line FileDesc))
     			(print FileLine)
     			(setq vs (vl-string->list FileLine))
     			(setq lst2 (append lst2 (list (ReadValue vs 1))))

				; читаем до
			  	(setq FileLine (read-line FileDesc))
     			(print FileLine)
     			(setq vs (vl-string->list FileLine))
     			(setq lst3 (append lst3 (list (ReadValue vs 1))))

				; читаем тип
			  	(setq FileLine (read-line FileDesc))
     			(print FileLine)
     			(setq vs (vl-string->list FileLine))
     			(setq lst4 (append lst4 (list (ReadValue vs 0))))
  			)

  			(setq geocol_g_otbor_active 		lst1)
  			(setq geocol_g_otbor_from 			lst2)
  			(setq geocol_g_otbor_to 			lst3)
  			(setq geocol_g_otbor_type 			lst4)

		  	; закрываем файл
  			(close FileDesc)
  		)
  	)
)

(defun SaveFile (FileName / FileDesc)

	(if UserClick
    	(progn 

  			; открываем файл для чтения
  			(setq FileDesc (open FileName "w"))
  
  			; печатаем наш заголовок
  			(princ "[GEOCOL 1.00]\n" FileDesc)
      
  			(princ "\n" FileDesc)
  
			(princ "[свойства]\n" FileDesc)

			(princ "номер                       = \"" FileDesc)
		  	(princ geocol_g_col_number FileDesc)
		  	(princ "\"\n" FileDesc)

		  	(princ "отметка устья               = " FileDesc)
		  	(princ geocol_g_col_label FileDesc)
		  	(princ "\n" FileDesc)

			(princ "дата                        = \"" FileDesc)
		  	(princ geocol_g_date FileDesc)
		  	(princ "\"\n" FileDesc)
		  
			(princ "глубина                     = " FileDesc)
		  	(princ geocol_g_deep FileDesc)
		  	(princ "\n" FileDesc)

			(princ "масштаб                     = " FileDesc)
		  	(princ geocol_g_scale FileDesc)
		  	(princ "\n" FileDesc)

		  	(princ "составил                    = \"" FileDesc)
		  	(princ geocol_g_creator FileDesc)
		  	(princ "\"\n" FileDesc)
 
		  	(princ "проверил                    = \"" FileDesc)
		  	(princ geocol_g_checker FileDesc)
		  	(princ "\"\n" FileDesc)

		  	(princ "отм. воды (появившаяся)     = " FileDesc)
		  	(princ geocol_g_water_arr FileDesc)
		  	(princ "\n" FileDesc)

		  	(princ "отм. воды (установившаяся)  = " FileDesc)
		  	(princ geocol_g_water_curr FileDesc)
		  	(princ "\n" FileDesc)

			(princ "\n" FileDesc)
		  
		  	(princ "[слои]\n" FileDesc)

  			(setq i 0)
  			(repeat 20
				(princ "    <слой" FileDesc)
    			(princ (+ i 1) FileDesc)
    			(princ ">\n" FileDesc)
    	
    			(princ "        активен                            = " FileDesc)
    			(princ (nth i geocol_g_layer_active) FileDesc)
				(princ "\n" FileDesc)

				(princ "        гео. индекс                        = \"" FileDesc)
    			(princ (nth i geocol_g_layer_index) FileDesc)
				(princ "\"\n" FileDesc)

    			(princ "        мощность слоя                      = " FileDesc)
    			(princ (nth i geocol_g_layer_power) FileDesc)
				(princ "\n" FileDesc)

				   
				(princ "        наим. и хар. пород                 = \"" FileDesc)
    			(princ (nth i geocol_g_layer_char) FileDesc)
				(princ "\"\n" FileDesc)

				(setq i (+ i 1))
  			)

  			(princ "\n" FileDesc)

  			(princ "[отборы]\n" FileDesc)
  			(setq i 0)

		  	(repeat 20
				(princ "    <отбор" FileDesc)
    			(princ (+ i 1) FileDesc)
    			(princ ">\n" FileDesc)

    			(princ "        активен                 = " FileDesc)
    			(princ (nth i geocol_g_otbor_active) FileDesc)
				(princ "\n" FileDesc)

				(princ "        глубина от              = " FileDesc)
    			(princ (nth i geocol_g_otbor_from) FileDesc)
				(princ "\n" FileDesc)

    			(princ "        глубина до              = " FileDesc)
    			(princ (nth i geocol_g_otbor_to) FileDesc)
				(princ "\n" FileDesc)

				(princ "        тип отбора              = " FileDesc)
    			(princ (nth i geocol_g_otbor_type) FileDesc)
				(princ "\n" FileDesc)

				(setq i (+ i 1))
  			)
  			(close FileDesc)
  		)
  	)  
)

(defun draw_otbor_sign  (x_cent y_cent / ent_list ctr l4)
  (setq ent_list (list '(0 . "LWPOLYLINE")))
  (setq ent_list (append ent_list (list  '(100 . "AcDbEntity") '(100 . "AcDbPolyline"))))
  (setq ent_list (append ent_list (list (cons '90 4))))
  (setq ent_list (append ent_list (list (cons '70 1))))
  (setq ent_list (append ent_list (list (cons '43 0.0))))
  (setq ent_list (append ent_list (list (list '10 (- x_cent 1.0) (- y_cent 1.0)))))
  (setq ent_list (append ent_list (list (list '10 (+ x_cent 1.0) (- y_cent 1.0)))))
  (setq ent_list (append ent_list (list (list '10 (+ x_cent 1.0) (+ y_cent 1.0)))))
  (setq ent_list (append ent_list (list (list '10 (- x_cent 1.0) (+ y_cent 1.0)))))
  (entmake ent_list)
  (setq l4 (entlast))
  (command "_bhatch")
  (command "_P")
  (command "_S")
  (command "_S")
  (command l4)
  (command "")
  (command "")


 )


(defun draw_distort_sign  (x_cent y_cent / ent_list ctr l4 ssize)
  (setq ssize 1)
  (setq ent_list (list '(0 . "LWPOLYLINE")))
  (setq ent_list (append ent_list (list  '(100 . "AcDbEntity") '(100 . "AcDbPolyline"))))
  (setq ent_list (append ent_list (list (cons '90 3))))
  (setq ent_list (append ent_list (list (cons '70 1))))
  (setq ent_list (append ent_list (list (cons '43 0.0))))
  (setq ent_list (append ent_list (list (list '10 x_cent  (+ y_cent ssize)))))
  (setq ent_list (append ent_list (list (list '10 (+ x_cent (* ssize (cos (/ pi 6)))) (- y_cent (* ssize (cos (/ pi 3))))))))
  (setq ent_list (append ent_list (list (list '10 (- x_cent (* ssize (cos (/ pi 6)))) (- y_cent (* ssize (cos (/ pi 3))))))))
  (entmake ent_list)
  (setq l4 (entlast))
  (command "_bhatch")
  (command "_P")
  (command "_S")
  (command "_S")
  (command l4)
  (command "")
  (command "")


 )