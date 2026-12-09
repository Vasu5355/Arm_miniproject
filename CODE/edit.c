#include<LPC21xx.h>
#include"lcd.h"
#include"lcd_definesh.h"
#include"delay.h"
#include"kpm.h"
#include"funs.h"
#include"ledstatus.h"

void edits(void)
	{
	unsigned char last;
	unsigned int num=0;
	unsigned int op;
		CmdLCD(CLEAR_LCD);
		StrLCD("Edit RTC");
		delay_ms(500);
		do{
			CmdLCD(CLEAR_LCD);
			StrLCD("1.HH2.MM3.SS4.Exit");			// Display menu: 1=Hours, 2=Minutes, 3=Seconds, 4=Exit
			op=ReadNum();											// Read single-digit menu choice from keypad
			delay_ms(300);
			CmdLCD(CLEAR_LCD);
			if (op == 1)											// Option 1: Edit Hours
				{                 		
            StrLCD("Enter hours:");     
            ReadNum2(&num, &last);      // Read multi-digit number from keypad into 'num'
            if (num <= 23) 
			 HOUR = num;
			 else
			 {
			 StrLCD(" Invalid hours");	//displays when hours are entered incorrect
			 delay_s(2);
			 CmdLCD(CLEAR_LCD);
			 break;
			 }  							// Update RTC HOUR register only if valid (0–23)
        		}
			else if (op == 2)									// Option 2: Edit Minutes
				{           
	            StrLCD("Enter Minutes:");   
	            ReadNum2(&num, &last);      // Read multi-digit number from keypad into 'num'
	            if (num <= 59) 
				 MIN = num;
				 else
				 {
				 StrLCD(" Invalid mins");	//displays when mins are entered incorrectly
				 delay_s(2);
				 CmdLCD(CLEAR_LCD);
				 break;
				 }  							
        	   							// Update RTC MIN register only if valid (0–59)
        		} 
			else if (op == 3)									// Option 3: Edit Seconds
				{           
            StrLCD("Enter Seconds:");   
            ReadNum2(&num, &last);      // Read multi-digit number from keypad into 'num'
            if (num <= 59) 
				SEC = num; 
			else
			 {
			 StrLCD(" Invalid secs");
			 delay_s(2);
			 CmdLCD(CLEAR_LCD);
			 break;
			 }  							// Update RTC HOUR register only if valid (0–23)
        	  							// Update RTC SEC register only if valid (0–59)
        }
			else if(op==25)
				{
					break;
				}
			led_status();											// Update LED status based on newly edited time
		}while(op!=4);
}
