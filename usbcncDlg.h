#include "usbcncDraw.h"
int Dlg01=1;
BOOL WINAPI MainuDlgProc1(HWND u_Dlg, UINT u_Msg, WPARAM w_Param, LPARAM l_Param)
{
	switch(u_Msg)
	{
		case WM_INITDIALOG://调用显示对话框的函数之前，用手改变对话框状态。
			if(Dlg01==1)
				EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON1),FALSE);
			else if(Dlg01==2)
				EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON2),FALSE);
			else if(Dlg01==3)
				EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON3),FALSE);
			else if(Dlg01==4)
				EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON4),FALSE);
			else if(Dlg01==5)
				EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON5),FALSE);
			else if(Dlg01==6)
				EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON6),FALSE);
			else if(Dlg01==7)
				EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON7),FALSE);
			else if(Dlg01==8)
				EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON8),FALSE);

			char Dlg_name[30];
			sprintf(Dlg_name,"%d",fishq[0].q10);
			SetDlgItemText(u_Dlg,IDC_EDIT1,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[0].q11);
			SetDlgItemText(u_Dlg,IDC_EDIT2,Dlg_name);
			sprintf(Dlg_name,"%d",fishq[0].q19);
			SetDlgItemText(u_Dlg,IDC_EDIT3,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[0].q12);
			SetDlgItemText(u_Dlg,IDC_EDIT4,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[0].q13*10000.0);
			SetDlgItemText(u_Dlg,IDC_EDIT5,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[0].q15*10000.0);
			SetDlgItemText(u_Dlg,IDC_EDIT7,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[0].q16);
			SetDlgItemText(u_Dlg,IDC_EDIT8,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[0].q17);
			SetDlgItemText(u_Dlg,IDC_EDIT9,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[0].q20);
			SetDlgItemText(u_Dlg,IDC_EDIT10,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[0].q22);
			SetDlgItemText(u_Dlg,IDC_EDIT11,Dlg_name);
			sprintf(Dlg_name,"%d",fishm2.tt);
			SetDlgItemText(u_Dlg,IDC_EDIT12,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[1].q52);
			SetDlgItemText(u_Dlg,IDC_EDIT13,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[2].q52);
			SetDlgItemText(u_Dlg,IDC_EDIT14,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[3].q52);
			SetDlgItemText(u_Dlg,IDC_EDIT15,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[4].q52);
			SetDlgItemText(u_Dlg,IDC_EDIT16,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[5].q52);
			SetDlgItemText(u_Dlg,IDC_EDIT17,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[6].q52);
			SetDlgItemText(u_Dlg,IDC_EDIT18,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[7].q52);
			SetDlgItemText(u_Dlg,IDC_EDIT19,Dlg_name);
			sprintf(Dlg_name,"%i",fish_o2);
			SetDlgItemText(u_Dlg,IDC_EDIT20,Dlg_name);
			if(fishq[0].q1 & (1UL<< 4))  CheckRadioButton(u_Dlg,IDC_RADIO5,IDC_RADIO6,IDC_RADIO5);
			else   CheckRadioButton(u_Dlg,IDC_RADIO5,IDC_RADIO6,IDC_RADIO6);
			if(fishq[0].q1 & (1UL<< 3))  CheckRadioButton(u_Dlg,IDC_RADIO7,IDC_RADIO8,IDC_RADIO7);
			else   CheckRadioButton(u_Dlg,IDC_RADIO7,IDC_RADIO8,IDC_RADIO8);
			if(fishq[0].q1 & (1UL<< 2))  CheckRadioButton(u_Dlg,IDC_RADIO9,IDC_RADIO10,IDC_RADIO9);
			else   CheckRadioButton(u_Dlg,IDC_RADIO9,IDC_RADIO10,IDC_RADIO10);
			if(fishq[0].q1 & (1UL<< 1))  CheckRadioButton(u_Dlg,IDC_RADIO11,IDC_RADIO12,IDC_RADIO11);
			else   CheckRadioButton(u_Dlg,IDC_RADIO11,IDC_RADIO12,IDC_RADIO12);
			if(fishq[0].q1 & (1UL<< 0))  CheckRadioButton(u_Dlg,IDC_RADIO13,IDC_RADIO14,IDC_RADIO13);
			else   CheckRadioButton(u_Dlg,IDC_RADIO13,IDC_RADIO14,IDC_RADIO14);

			sprintf(Dlg_name,"%c",fishq[Dlg01].q1);
			SetDlgItemText(u_Dlg,IDC_EDIT30,Dlg_name);
			sprintf(Dlg_name,"%d",fishq[Dlg01].q2);
			SetDlgItemText(u_Dlg,IDC_EDIT31,Dlg_name);
			sprintf(Dlg_name,"%d",fishq[Dlg01].q3);
			SetDlgItemText(u_Dlg,IDC_EDIT32,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[Dlg01].q4);
			SetDlgItemText(u_Dlg,IDC_EDIT33,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[Dlg01].q5);
			SetDlgItemText(u_Dlg,IDC_EDIT34,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[Dlg01].q6);
			SetDlgItemText(u_Dlg,IDC_EDIT35,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[Dlg01].q7);
			SetDlgItemText(u_Dlg,IDC_EDIT36,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[Dlg01].q8);
			SetDlgItemText(u_Dlg,IDC_EDIT37,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[Dlg01].q9);
			SetDlgItemText(u_Dlg,IDC_EDIT38,Dlg_name);
			sprintf(Dlg_name,"%d",fishq[Dlg01].q10);
			SetDlgItemText(u_Dlg,IDC_EDIT39,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[Dlg01].q11);
			SetDlgItemText(u_Dlg,IDC_EDIT40,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[Dlg01].q12);
			SetDlgItemText(u_Dlg,IDC_EDIT41,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[Dlg01].q13*10000.0);
			SetDlgItemText(u_Dlg,IDC_EDIT42,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[Dlg01].q14);
			SetDlgItemText(u_Dlg,IDC_EDIT43,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[Dlg01].q15);
			SetDlgItemText(u_Dlg,IDC_EDIT44,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[Dlg01].q16);
			SetDlgItemText(u_Dlg,IDC_EDIT45,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[Dlg01].q17);
			SetDlgItemText(u_Dlg,IDC_EDIT46,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[Dlg01].q18);
			SetDlgItemText(u_Dlg,IDC_EDIT47,Dlg_name);
			sprintf(Dlg_name,"%d",fishq[Dlg01].q19);
			SetDlgItemText(u_Dlg,IDC_EDIT48,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[Dlg01].q20);
			SetDlgItemText(u_Dlg,IDC_EDIT49,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[Dlg01].q21);
			SetDlgItemText(u_Dlg,IDC_EDIT50,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[Dlg01].q22);
			SetDlgItemText(u_Dlg,IDC_EDIT51,Dlg_name);
			sprintf(Dlg_name,"%g",fishq[Dlg01].q23);
			SetDlgItemText(u_Dlg,IDC_EDIT52,Dlg_name);

			break;
		case WM_COMMAND://响应窗口消息,本窗口已经创建完毕IDC_BUTTON1
			if(LOWORD(w_Param)==IDOK || LOWORD(w_Param)==IDC_BUTTON1 || LOWORD(w_Param)==IDC_BUTTON2 || LOWORD(w_Param)==IDC_BUTTON3 || LOWORD(w_Param)==IDC_BUTTON4 || LOWORD(w_Param)==IDC_BUTTON5 || LOWORD(w_Param)==IDC_BUTTON6 || LOWORD(w_Param)==IDC_BUTTON7 || LOWORD(w_Param)==IDC_BUTTON8)
			{
				char Dlg_name[30];
				GetDlgItemText(u_Dlg,IDC_EDIT30,Dlg_name,30);
				fishq[Dlg01].q1=Dlg_name[0];
				GetDlgItemText(u_Dlg,IDC_EDIT31,Dlg_name,30);
				if(atoi(Dlg_name)==1)	fishq[Dlg01].q2=1;
				else					fishq[Dlg01].q2=0;
				GetDlgItemText(u_Dlg,IDC_EDIT32,Dlg_name,30);
				if(atoi(Dlg_name)==1)	fishq[Dlg01].q3=1;
				else					fishq[Dlg01].q3=0;
				GetDlgItemText(u_Dlg,IDC_EDIT33,Dlg_name,30);
				fishq[Dlg01].q4=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT34,Dlg_name,30);
				fishq[Dlg01].q5=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT35,Dlg_name,30);
				fishq[Dlg01].q6=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT36,Dlg_name,30);
				fishq[Dlg01].q7=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT37,Dlg_name,30);
				fishq[Dlg01].q8=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT38,Dlg_name,30);
				fishq[Dlg01].q9=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT39,Dlg_name,30);
				fishq[Dlg01].q10=atoi(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT40,Dlg_name,30);
				fishq[Dlg01].q11=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT41,Dlg_name,30);
				fishq[Dlg01].q12=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT42,Dlg_name,30);
				fishq[Dlg01].q13=atof(Dlg_name)/10000.0;
				GetDlgItemText(u_Dlg,IDC_EDIT43,Dlg_name,30);
				fishq[Dlg01].q14=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT44,Dlg_name,30);
				fishq[Dlg01].q15=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT45,Dlg_name,30);
				fishq[Dlg01].q16=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT46,Dlg_name,30);
				fishq[Dlg01].q17=atoi(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT47,Dlg_name,30);
				fishq[Dlg01].q18=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT48,Dlg_name,30);
				fishq[Dlg01].q19=atoi(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT49,Dlg_name,30);
				fishq[Dlg01].q20=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT50,Dlg_name,30);
				fishq[Dlg01].q21=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT51,Dlg_name,30);
				fishq[Dlg01].q22=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT52,Dlg_name,30);
				fishq[Dlg01].q23=atof(Dlg_name);

				if( LOWORD(w_Param) == IDC_BUTTON1)//轴1
				{
					Dlg01=1;
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON1),FALSE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON2),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON3),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON4),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON5),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON6),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON7),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON8),TRUE);
				}
				else if( LOWORD(w_Param) == IDC_BUTTON2)//轴2
				{
					Dlg01=2;
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON1),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON2),FALSE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON3),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON4),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON5),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON6),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON7),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON8),TRUE);
				}
				else if( LOWORD(w_Param) == IDC_BUTTON3)//轴3
				{
					Dlg01=3;
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON1),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON2),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON3),FALSE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON4),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON5),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON6),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON7),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON8),TRUE);
				}
				else if( LOWORD(w_Param) == IDC_BUTTON4)//轴4
				{
					Dlg01=4;
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON1),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON2),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON3),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON4),FALSE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON5),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON6),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON7),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON8),TRUE);
				}
				else if( LOWORD(w_Param) == IDC_BUTTON5)//轴5
				{
					Dlg01=5;
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON1),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON2),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON3),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON4),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON5),FALSE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON6),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON7),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON8),TRUE);
				}
				else if( LOWORD(w_Param) == IDC_BUTTON6)//轴6
				{
					Dlg01=6;
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON1),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON2),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON3),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON4),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON5),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON6),FALSE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON7),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON8),TRUE);
				}
				else if( LOWORD(w_Param) == IDC_BUTTON7)//轴7
				{
					Dlg01=7;
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON1),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON2),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON3),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON4),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON5),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON6),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON7),FALSE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON8),TRUE);
				}
				else if( LOWORD(w_Param) == IDC_BUTTON8)//轴8
				{
					Dlg01=8;
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON1),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON2),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON3),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON4),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON5),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON6),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON7),TRUE);
					EnableWindow(GetDlgItem(u_Dlg,IDC_BUTTON8),FALSE);
				}
				sprintf(Dlg_name,"%c",fishq[Dlg01].q1);
				SetDlgItemText(u_Dlg,IDC_EDIT30,Dlg_name);
				sprintf(Dlg_name,"%d",fishq[Dlg01].q2);
				SetDlgItemText(u_Dlg,IDC_EDIT31,Dlg_name);
				sprintf(Dlg_name,"%d",fishq[Dlg01].q3);
				SetDlgItemText(u_Dlg,IDC_EDIT32,Dlg_name);
				sprintf(Dlg_name,"%g",fishq[Dlg01].q4);
				SetDlgItemText(u_Dlg,IDC_EDIT33,Dlg_name);
				sprintf(Dlg_name,"%g",fishq[Dlg01].q5);
				SetDlgItemText(u_Dlg,IDC_EDIT34,Dlg_name);
				sprintf(Dlg_name,"%g",fishq[Dlg01].q6);
				SetDlgItemText(u_Dlg,IDC_EDIT35,Dlg_name);
				sprintf(Dlg_name,"%g",fishq[Dlg01].q7);
				SetDlgItemText(u_Dlg,IDC_EDIT36,Dlg_name);
				sprintf(Dlg_name,"%g",fishq[Dlg01].q8);
				SetDlgItemText(u_Dlg,IDC_EDIT37,Dlg_name);
				sprintf(Dlg_name,"%g",fishq[Dlg01].q9);
				SetDlgItemText(u_Dlg,IDC_EDIT38,Dlg_name);
				sprintf(Dlg_name,"%d",fishq[Dlg01].q10);
				SetDlgItemText(u_Dlg,IDC_EDIT39,Dlg_name);
				sprintf(Dlg_name,"%g",fishq[Dlg01].q11);
				SetDlgItemText(u_Dlg,IDC_EDIT40,Dlg_name);
				sprintf(Dlg_name,"%g",fishq[Dlg01].q12);
				SetDlgItemText(u_Dlg,IDC_EDIT41,Dlg_name);
				sprintf(Dlg_name,"%g",fishq[Dlg01].q13*10000.0);
				SetDlgItemText(u_Dlg,IDC_EDIT42,Dlg_name);
				sprintf(Dlg_name,"%g",fishq[Dlg01].q14);
				SetDlgItemText(u_Dlg,IDC_EDIT43,Dlg_name);
				sprintf(Dlg_name,"%g",fishq[Dlg01].q15);
				SetDlgItemText(u_Dlg,IDC_EDIT44,Dlg_name);
				sprintf(Dlg_name,"%g",fishq[Dlg01].q16);
				SetDlgItemText(u_Dlg,IDC_EDIT45,Dlg_name);
				sprintf(Dlg_name,"%g",fishq[Dlg01].q17);
				SetDlgItemText(u_Dlg,IDC_EDIT46,Dlg_name);
				sprintf(Dlg_name,"%g",fishq[Dlg01].q18);
				SetDlgItemText(u_Dlg,IDC_EDIT47,Dlg_name);
				sprintf(Dlg_name,"%d",fishq[Dlg01].q19);
				SetDlgItemText(u_Dlg,IDC_EDIT48,Dlg_name);
				sprintf(Dlg_name,"%g",fishq[Dlg01].q20);
				SetDlgItemText(u_Dlg,IDC_EDIT49,Dlg_name);
				sprintf(Dlg_name,"%g",fishq[Dlg01].q21);
				SetDlgItemText(u_Dlg,IDC_EDIT50,Dlg_name);
				sprintf(Dlg_name,"%g",fishq[Dlg01].q22);
				SetDlgItemText(u_Dlg,IDC_EDIT51,Dlg_name);
				sprintf(Dlg_name,"%g",fishq[Dlg01].q23);
				SetDlgItemText(u_Dlg,IDC_EDIT52,Dlg_name);
				
				if( LOWORD(w_Param) == IDOK)//OK按扭
				{
					GetDlgItemText(u_Dlg,IDC_EDIT1,Dlg_name,30);
					fishq[0].q10=atoi(Dlg_name);
					GetDlgItemText(u_Dlg,IDC_EDIT2,Dlg_name,30);
					fishq[0].q11=atof(Dlg_name);
					GetDlgItemText(u_Dlg,IDC_EDIT3,Dlg_name,30);
					fishq[0].q19=atoi(Dlg_name);
					GetDlgItemText(u_Dlg,IDC_EDIT4,Dlg_name,30);
					fishq[0].q12=atof(Dlg_name);
					GetDlgItemText(u_Dlg,IDC_EDIT5,Dlg_name,30);
					fishq[0].q13=atof(Dlg_name)/10000.0;
					GetDlgItemText(u_Dlg,IDC_EDIT7,Dlg_name,30);
					fishq[0].q15=atof(Dlg_name)/10000.0;
					GetDlgItemText(u_Dlg,IDC_EDIT8,Dlg_name,30);
					fishq[0].q16=atof(Dlg_name);
					GetDlgItemText(u_Dlg,IDC_EDIT9,Dlg_name,30);
					fishq[0].q17=atof(Dlg_name);
					GetDlgItemText(u_Dlg,IDC_EDIT10,Dlg_name,30);
					fishq[0].q20=atof(Dlg_name);
					GetDlgItemText(u_Dlg,IDC_EDIT11,Dlg_name,30);
					fishq[0].q22=atof(Dlg_name);
					GetDlgItemText(u_Dlg,IDC_EDIT12,Dlg_name,30);
					fishm2.tt=atoi(Dlg_name);
					GetDlgItemText(u_Dlg,IDC_EDIT13,Dlg_name,30);
					fishq[1].q52=atof(Dlg_name);
					GetDlgItemText(u_Dlg,IDC_EDIT14,Dlg_name,30);
					fishq[2].q52=atof(Dlg_name);
					GetDlgItemText(u_Dlg,IDC_EDIT15,Dlg_name,30);
					fishq[3].q52=atof(Dlg_name);
					GetDlgItemText(u_Dlg,IDC_EDIT16,Dlg_name,30);
					fishq[4].q52=atof(Dlg_name);
					GetDlgItemText(u_Dlg,IDC_EDIT17,Dlg_name,30);
					fishq[5].q52=atof(Dlg_name);
					GetDlgItemText(u_Dlg,IDC_EDIT18,Dlg_name,30);
					fishq[6].q52=atof(Dlg_name);
					GetDlgItemText(u_Dlg,IDC_EDIT19,Dlg_name,30);
					fishq[7].q52=atof(Dlg_name);
					GetDlgItemText(u_Dlg,IDC_EDIT20,Dlg_name,30);
					fish_o2=atoi(Dlg_name);

					if(BST_CHECKED==IsDlgButtonChecked(u_Dlg,IDC_RADIO5))   fishq[0].q1=fishq[0].q1 | (1UL<< 4);
					else													fishq[0].q1=fishq[0].q1 & ~(1UL<< 4);
					if(BST_CHECKED==IsDlgButtonChecked(u_Dlg,IDC_RADIO7))   fishq[0].q1=fishq[0].q1 | (1UL<< 3);
					else													fishq[0].q1=fishq[0].q1 & ~(1UL<< 3);
					if(BST_CHECKED==IsDlgButtonChecked(u_Dlg,IDC_RADIO9))   fishq[0].q1=fishq[0].q1 | (1UL<< 2);
					else													fishq[0].q1=fishq[0].q1 & ~(1UL<< 2);
					if(BST_CHECKED==IsDlgButtonChecked(u_Dlg,IDC_RADIO11))   fishq[0].q1=fishq[0].q1 | (1UL<< 1);
					else													fishq[0].q1=fishq[0].q1 & ~(1UL<< 1);
					if(BST_CHECKED==IsDlgButtonChecked(u_Dlg,IDC_RADIO13))   fishq[0].q1=fishq[0].q1 | (1UL<< 0);
					else													fishq[0].q1=fishq[0].q1 & ~(1UL<< 0);

					fishq[0].q14=fishq[0].q11*fishq[0].q19*60.0;
					EnableWindow(GetDlgItem(hWnd,1001),TRUE);
					EndDialog(u_Dlg, 0);
					return TRUE;
				}
			}
			else if( LOWORD(w_Param) == IDCANCEL)//取消
			{
				EnableWindow(GetDlgItem(hWnd,1001),TRUE);
				EndDialog(u_Dlg, 0);
				return TRUE;
			}
			break;
		case WM_CLOSE:
			EnableWindow(GetDlgItem(hWnd,1001),TRUE);
			EndDialog(u_Dlg, 0);
			break;
		case WM_QUIT://退出对话框
			EnableWindow(GetDlgItem(hWnd,1001),TRUE);
			EndDialog(u_Dlg, 0);
			break;
	}
	return FALSE;
}

BOOL WINAPI MainuDlgProc2(HWND u_Dlg, UINT u_Msg, WPARAM w_Param, LPARAM l_Param)
{
	switch(u_Msg)
	{
		case WM_INITDIALOG://调用显示对话框的函数之前，用手改变对话框状态。
			char Dlg_name[30];
			sprintf(Dlg_name,"%c",fishq[1].q1);
			SetDlgItemText(u_Dlg,IDC_STATIC1,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC9,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC17,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC25,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC33,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC41,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC49,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC57,Dlg_name);
			
			sprintf(Dlg_name,"%c",fishq[2].q1);
			SetDlgItemText(u_Dlg,IDC_STATIC2,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC10,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC18,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC26,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC34,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC42,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC50,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC58,Dlg_name);
			
			sprintf(Dlg_name,"%c",fishq[3].q1);
			SetDlgItemText(u_Dlg,IDC_STATIC3,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC11,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC19,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC27,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC35,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC43,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC51,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC59,Dlg_name);
			
			sprintf(Dlg_name,"%c",fishq[4].q1);
			SetDlgItemText(u_Dlg,IDC_STATIC4,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC12,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC20,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC28,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC36,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC44,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC52,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC60,Dlg_name);
			
			sprintf(Dlg_name,"%c",fishq[5].q1);
			SetDlgItemText(u_Dlg,IDC_STATIC5,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC13,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC21,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC29,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC37,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC45,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC53,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC61,Dlg_name);
			
			sprintf(Dlg_name,"%c",fishq[6].q1);
			SetDlgItemText(u_Dlg,IDC_STATIC6,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC14,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC22,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC30,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC38,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC46,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC54,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC62,Dlg_name);
			
			sprintf(Dlg_name,"%c",fishq[7].q1);
			SetDlgItemText(u_Dlg,IDC_STATIC7,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC15,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC23,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC31,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC39,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC47,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC55,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC63,Dlg_name);
			
			sprintf(Dlg_name,"%c",fishq[8].q1);
			SetDlgItemText(u_Dlg,IDC_STATIC8,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC16,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC24,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC32,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC40,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC48,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC56,Dlg_name);
			SetDlgItemText(u_Dlg,IDC_STATIC64,Dlg_name);

			sprintf(Dlg_name,"%.3f",work_x[0]);
			SetDlgItemText(u_Dlg,IDC_EDIT1,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_y[0]);
			SetDlgItemText(u_Dlg,IDC_EDIT2,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_z[0]);
			SetDlgItemText(u_Dlg,IDC_EDIT3,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_a[0]);
			SetDlgItemText(u_Dlg,IDC_EDIT4,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_b[0]);
			SetDlgItemText(u_Dlg,IDC_EDIT5,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_c[0]);
			SetDlgItemText(u_Dlg,IDC_EDIT6,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_d[0]);
			SetDlgItemText(u_Dlg,IDC_EDIT7,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_e[0]);
			SetDlgItemText(u_Dlg,IDC_EDIT8,Dlg_name);

			sprintf(Dlg_name,"%.3f",work_x[1]);//G54
			SetDlgItemText(u_Dlg,IDC_EDIT9,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_y[1]);
			SetDlgItemText(u_Dlg,IDC_EDIT10,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_z[1]);
			SetDlgItemText(u_Dlg,IDC_EDIT11,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_a[1]);
			SetDlgItemText(u_Dlg,IDC_EDIT12,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_b[1]);
			SetDlgItemText(u_Dlg,IDC_EDIT13,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_c[1]);
			SetDlgItemText(u_Dlg,IDC_EDIT14,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_d[1]);
			SetDlgItemText(u_Dlg,IDC_EDIT15,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_e[1]);
			SetDlgItemText(u_Dlg,IDC_EDIT16,Dlg_name);

			sprintf(Dlg_name,"%.3f",work_x[2]);//G55
			SetDlgItemText(u_Dlg,IDC_EDIT17,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_y[2]);
			SetDlgItemText(u_Dlg,IDC_EDIT18,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_z[2]);
			SetDlgItemText(u_Dlg,IDC_EDIT19,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_a[2]);
			SetDlgItemText(u_Dlg,IDC_EDIT20,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_b[2]);
			SetDlgItemText(u_Dlg,IDC_EDIT21,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_c[2]);
			SetDlgItemText(u_Dlg,IDC_EDIT22,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_d[2]);
			SetDlgItemText(u_Dlg,IDC_EDIT23,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_e[2]);
			SetDlgItemText(u_Dlg,IDC_EDIT24,Dlg_name);

			sprintf(Dlg_name,"%.3f",work_x[3]);//G56
			SetDlgItemText(u_Dlg,IDC_EDIT25,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_y[3]);
			SetDlgItemText(u_Dlg,IDC_EDIT26,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_z[3]);
			SetDlgItemText(u_Dlg,IDC_EDIT27,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_a[3]);
			SetDlgItemText(u_Dlg,IDC_EDIT28,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_b[3]);
			SetDlgItemText(u_Dlg,IDC_EDIT29,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_c[3]);
			SetDlgItemText(u_Dlg,IDC_EDIT30,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_d[3]);
			SetDlgItemText(u_Dlg,IDC_EDIT31,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_e[3]);
			SetDlgItemText(u_Dlg,IDC_EDIT32,Dlg_name);

			sprintf(Dlg_name,"%.3f",work_x[4]);//G57
			SetDlgItemText(u_Dlg,IDC_EDIT33,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_y[4]);
			SetDlgItemText(u_Dlg,IDC_EDIT34,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_z[4]);
			SetDlgItemText(u_Dlg,IDC_EDIT35,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_a[4]);
			SetDlgItemText(u_Dlg,IDC_EDIT36,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_b[4]);
			SetDlgItemText(u_Dlg,IDC_EDIT37,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_c[4]);
			SetDlgItemText(u_Dlg,IDC_EDIT38,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_d[4]);
			SetDlgItemText(u_Dlg,IDC_EDIT39,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_e[4]);
			SetDlgItemText(u_Dlg,IDC_EDIT40,Dlg_name);

			sprintf(Dlg_name,"%.3f",work_x[5]);//G58
			SetDlgItemText(u_Dlg,IDC_EDIT41,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_y[5]);
			SetDlgItemText(u_Dlg,IDC_EDIT42,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_z[5]);
			SetDlgItemText(u_Dlg,IDC_EDIT43,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_a[5]);
			SetDlgItemText(u_Dlg,IDC_EDIT44,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_b[5]);
			SetDlgItemText(u_Dlg,IDC_EDIT45,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_c[5]);
			SetDlgItemText(u_Dlg,IDC_EDIT46,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_d[5]);
			SetDlgItemText(u_Dlg,IDC_EDIT47,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_e[5]);
			SetDlgItemText(u_Dlg,IDC_EDIT48,Dlg_name);

			sprintf(Dlg_name,"%.3f",work_x[6]);//G59
			SetDlgItemText(u_Dlg,IDC_EDIT49,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_y[6]);
			SetDlgItemText(u_Dlg,IDC_EDIT50,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_z[6]);
			SetDlgItemText(u_Dlg,IDC_EDIT51,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_a[6]);
			SetDlgItemText(u_Dlg,IDC_EDIT52,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_b[6]);
			SetDlgItemText(u_Dlg,IDC_EDIT53,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_c[6]);
			SetDlgItemText(u_Dlg,IDC_EDIT54,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_d[6]);
			SetDlgItemText(u_Dlg,IDC_EDIT55,Dlg_name);
			sprintf(Dlg_name,"%.3f",work_e[6]);
			SetDlgItemText(u_Dlg,IDC_EDIT56,Dlg_name);

			sprintf(Dlg_name,"%.3f",fishm2.cy01);//G68/G69
			SetDlgItemText(u_Dlg,IDC_EDIT57,Dlg_name);
			sprintf(Dlg_name,"%.3f",fishm2.cy02);
			SetDlgItemText(u_Dlg,IDC_EDIT58,Dlg_name);
			sprintf(Dlg_name,"%.3f",fishm2.cy03);
			SetDlgItemText(u_Dlg,IDC_EDIT59,Dlg_name);
			sprintf(Dlg_name,"%.3f",fishm2.cy04);
			SetDlgItemText(u_Dlg,IDC_EDIT60,Dlg_name);
			sprintf(Dlg_name,"%.3f",fishm2.cy05);
			SetDlgItemText(u_Dlg,IDC_EDIT61,Dlg_name);
			sprintf(Dlg_name,"%.3f",fishm2.cy06);
			SetDlgItemText(u_Dlg,IDC_EDIT62,Dlg_name);
			sprintf(Dlg_name,"%.3f",fishm2.cy07);
			SetDlgItemText(u_Dlg,IDC_EDIT63,Dlg_name);
			sprintf(Dlg_name,"%.3f",fishm2.cy08);
			SetDlgItemText(u_Dlg,IDC_EDIT64,Dlg_name);

			break;
		case WM_COMMAND://响应窗口消息,本窗口已经创建完毕IDC_BUTTON1
			if( LOWORD(w_Param) == IDC_BUTTON71)//按下G54
			{
				fishm1.g54=fishm2.g54=1;
				return TRUE;
			}
			else if( LOWORD(w_Param) == IDC_BUTTON72)//按下G55
			{
				fishm1.g54=fishm2.g54=2;
				return TRUE;
			}
			else if( LOWORD(w_Param) == IDC_BUTTON73)//按下G56
			{
				fishm1.g54=fishm2.g54=3;
				return TRUE;
			}
			else if( LOWORD(w_Param) == IDC_BUTTON74)//按下G57
			{
				fishm1.g54=fishm2.g54=4;
				return TRUE;
			}
			else if( LOWORD(w_Param) == IDC_BUTTON75)//按下G58
			{
				fishm1.g54=fishm2.g54=5;
				return TRUE;
			}
			else if( LOWORD(w_Param) == IDC_BUTTON76)//按下G59
			{
				fishm1.g54=fishm2.g54=6;
				return TRUE;
			}
			else if( LOWORD(w_Param) == IDOK)//输入
			{
				char Dlg_name[30];
				GetDlgItemText(u_Dlg,IDC_EDIT1,Dlg_name,30);
				work_x[0]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT2,Dlg_name,30);
				work_y[0]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT3,Dlg_name,30);
				work_z[0]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT4,Dlg_name,30);
				work_a[0]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT5,Dlg_name,30);
				work_b[0]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT6,Dlg_name,30);
				work_c[0]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT7,Dlg_name,30);
				work_d[0]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT8,Dlg_name,30);
				work_e[0]=atof(Dlg_name);

				GetDlgItemText(u_Dlg,IDC_EDIT9,Dlg_name,30);
				work_x[1]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT10,Dlg_name,30);
				work_y[1]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT11,Dlg_name,30);
				work_z[1]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT12,Dlg_name,30);
				work_a[1]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT13,Dlg_name,30);
				work_b[1]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT14,Dlg_name,30);
				work_c[1]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT15,Dlg_name,30);
				work_d[1]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT16,Dlg_name,30);
				work_e[1]=atof(Dlg_name);

				GetDlgItemText(u_Dlg,IDC_EDIT17,Dlg_name,30);
				work_x[2]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT18,Dlg_name,30);
				work_y[2]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT19,Dlg_name,30);
				work_z[2]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT20,Dlg_name,30);
				work_a[2]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT21,Dlg_name,30);
				work_b[2]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT22,Dlg_name,30);
				work_c[2]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT23,Dlg_name,30);
				work_d[2]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT24,Dlg_name,30);
				work_e[2]=atof(Dlg_name);

				GetDlgItemText(u_Dlg,IDC_EDIT25,Dlg_name,30);
				work_x[3]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT26,Dlg_name,30);
				work_y[3]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT27,Dlg_name,30);
				work_z[3]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT28,Dlg_name,30);
				work_a[3]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT29,Dlg_name,30);
				work_b[3]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT30,Dlg_name,30);
				work_c[3]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT31,Dlg_name,30);
				work_d[3]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT32,Dlg_name,30);
				work_e[3]=atof(Dlg_name);

				GetDlgItemText(u_Dlg,IDC_EDIT33,Dlg_name,30);
				work_x[4]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT34,Dlg_name,30);
				work_y[4]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT35,Dlg_name,30);
				work_z[4]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT36,Dlg_name,30);
				work_a[4]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT37,Dlg_name,30);
				work_b[4]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT38,Dlg_name,30);
				work_c[4]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT39,Dlg_name,30);
				work_d[4]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT40,Dlg_name,30);
				work_e[4]=atof(Dlg_name);
			
				GetDlgItemText(u_Dlg,IDC_EDIT41,Dlg_name,30);
				work_x[5]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT42,Dlg_name,30);
				work_y[5]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT43,Dlg_name,30);
				work_z[5]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT44,Dlg_name,30);
				work_a[5]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT45,Dlg_name,30);
				work_b[5]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT46,Dlg_name,30);
				work_c[5]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT47,Dlg_name,30);
				work_d[5]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT48,Dlg_name,30);
				work_e[5]=atof(Dlg_name);

				GetDlgItemText(u_Dlg,IDC_EDIT49,Dlg_name,30);
				work_x[6]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT50,Dlg_name,30);
				work_y[6]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT51,Dlg_name,30);
				work_z[6]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT52,Dlg_name,30);
				work_a[6]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT53,Dlg_name,30);
				work_b[6]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT54,Dlg_name,30);
				work_c[6]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT55,Dlg_name,30);
				work_d[6]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT56,Dlg_name,30);
				work_e[6]=atof(Dlg_name);

				if(fishm2.g68==68)
				{
					if(fishq[0].q10==7546||fishq[0].q10==7556||fishq[0].q10==7545||fishq[0].q10==7554)
					{
						fish_a05=(work_x[fishm2.g54]+work_x[0])*cos(fishm2.th5*PI/180.0)+(fishq[5].q9*(work_y[fishm2.g54]+work_y[0])-fishq[5].q8*(work_z[fishm2.g54]+work_z[0]))*sin(fishm2.th5*PI/180.0)+fishq[5].q7*(fishq[5].q7*(work_x[fishm2.g54]+work_x[0])+fishq[5].q8*(work_y[fishm2.g54]+work_y[0])+fishq[5].q9*(work_z[fishm2.g54]+work_z[0]))*(1-cos(fishm2.th5*PI/180.0));
						fish_b05=(work_y[fishm2.g54]+work_y[0])*cos(fishm2.th5*PI/180.0)+(fishq[5].q7*(work_z[fishm2.g54]+work_z[0])-fishq[5].q9*(work_x[fishm2.g54]+work_x[0]))*sin(fishm2.th5*PI/180.0)+fishq[5].q8*(fishq[5].q7*(work_x[fishm2.g54]+work_x[0])+fishq[5].q8*(work_y[fishm2.g54]+work_y[0])+fishq[5].q9*(work_z[fishm2.g54]+work_z[0]))*(1-cos(fishm2.th5*PI/180.0));
						fish_c05=(work_z[fishm2.g54]+work_z[0])*cos(fishm2.th5*PI/180.0)+(fishq[5].q8*(work_x[fishm2.g54]+work_x[0])-fishq[5].q7*(work_y[fishm2.g54]+work_y[0]))*sin(fishm2.th5*PI/180.0)+fishq[5].q9*(fishq[5].q7*(work_x[fishm2.g54]+work_x[0])+fishq[5].q8*(work_y[fishm2.g54]+work_y[0])+fishq[5].q9*(work_z[fishm2.g54]+work_z[0]))*(1-cos(fishm2.th5*PI/180.0));
						fishm2.cy01=(fish_a05+fishq[4].q4)*cos(fishm2.th4*PI/180.0)+(fishq[4].q9*(fish_b05+fishq[4].q5)-fishq[4].q8*(fish_c05+fishq[4].q6))*sin(fishm2.th4*PI/180.0)+fishq[4].q7*(fishq[4].q7*(fish_a05+fishq[4].q4)+fishq[4].q8*(fish_b05+fishq[4].q5)+fishq[4].q9*(fish_c05+fishq[4].q6))*(1-cos(fishm2.th4*PI/180.0))-fishq[4].q4;
						fishm2.cy02=(fish_b05+fishq[4].q5)*cos(fishm2.th4*PI/180.0)+(fishq[4].q7*(fish_c05+fishq[4].q6)-fishq[4].q9*(fish_a05+fishq[4].q4))*sin(fishm2.th4*PI/180.0)+fishq[4].q8*(fishq[4].q7*(fish_a05+fishq[4].q4)+fishq[4].q8*(fish_b05+fishq[4].q5)+fishq[4].q9*(fish_c05+fishq[4].q6))*(1-cos(fishm2.th4*PI/180.0))-fishq[4].q5;
						fishm2.cy03=(fish_c05+fishq[4].q6)*cos(fishm2.th4*PI/180.0)+(fishq[4].q8*(fish_a05+fishq[4].q4)-fishq[4].q7*(fish_b05+fishq[4].q5))*sin(fishm2.th4*PI/180.0)+fishq[4].q9*(fishq[4].q7*(fish_a05+fishq[4].q4)+fishq[4].q8*(fish_b05+fishq[4].q5)+fishq[4].q9*(fish_c05+fishq[4].q6))*(1-cos(fishm2.th4*PI/180.0))-fishq[4].q6;
					}
					else if(fishq[0].q10==7521 || fishq[0].q10==7512 || fishq[0].q10==7532 || fishq[0].q10==7531)//双摆头
					{
						fish_x05=fishq[5].q4*cos(-fishm2.th5*PI/180.0)+(fishq[5].q9*fishq[5].q5-fishq[5].q8*(fishq[5].q6-fishm2.h1))*sin(-fishm2.th5*PI/180.0)+fishq[5].q7*(fishq[5].q7*fishq[5].q4+fishq[5].q8*fishq[5].q5+fishq[5].q9*(fishq[5].q6-fishm2.h1))*(1-cos(-fishm2.th5*PI/180.0));
						fish_y05=fishq[5].q5*cos(-fishm2.th5*PI/180.0)+(fishq[5].q7*(fishq[5].q6-fishm2.h1)-fishq[5].q9*fishq[5].q4)*sin(-fishm2.th5*PI/180.0)+fishq[5].q8*(fishq[5].q7*fishq[5].q4+fishq[5].q8*fishq[5].q5+fishq[5].q9*(fishq[5].q6-fishm2.h1))*(1-cos(-fishm2.th5*PI/180.0));
						fish_z05=(fishq[5].q6-fishm2.h1)*cos(-fishm2.th5*PI/180.0)+(fishq[5].q8*fishq[5].q4-fishq[5].q7*fishq[5].q5)*sin(-fishm2.th5*PI/180.0)+fishq[5].q9*(fishq[5].q7*fishq[5].q4+fishq[5].q8*fishq[5].q5+fishq[5].q9*(fishq[5].q6-fishm2.h1))*(1-cos(-fishm2.th5*PI/180.0));
						fishm2.cy01=(work_x[fishm2.g54]+work_x[0])+((fishq[4].q4+fish_x05)*cos(-fishm2.th4*PI/180.0)+(fishq[4].q9*(fishq[4].q5+fish_y05)-fishq[4].q8*(fishq[4].q6+fish_z05))*sin(-fishm2.th4*PI/180.0)+fishq[4].q7*(fishq[4].q7*(fishq[4].q4+fish_x05)+fishq[4].q8*(fishq[4].q5+fish_y05)+fishq[4].q9*(fishq[4].q6+fish_z05))*(1-cos(-fishm2.th4*PI/180.0)));
						fishm2.cy02=(work_y[fishm2.g54]+work_y[0])+((fishq[4].q5+fish_y05)*cos(-fishm2.th4*PI/180.0)+(fishq[4].q7*(fishq[4].q6+fish_z05)-fishq[4].q9*(fishq[4].q4+fish_x05))*sin(-fishm2.th4*PI/180.0)+fishq[4].q8*(fishq[4].q7*(fishq[4].q4+fish_x05)+fishq[4].q8*(fishq[4].q5+fish_y05)+fishq[4].q9*(fishq[4].q6+fish_z05))*(1-cos(-fishm2.th4*PI/180.0)));
						fishm2.cy03=(work_z[fishm2.g54]+work_z[0])+((fishq[4].q6+fish_z05)*cos(-fishm2.th4*PI/180.0)+(fishq[4].q8*(fishq[4].q4+fish_x05)-fishq[4].q7*(fishq[4].q5+fish_y05))*sin(-fishm2.th4*PI/180.0)+fishq[4].q9*(fishq[4].q7*(fishq[4].q4+fish_x05)+fishq[4].q8*(fishq[4].q5+fish_y05)+fishq[4].q9*(fishq[4].q6+fish_z05))*(1-cos(-fishm2.th4*PI/180.0)));
					}
					else if(fishq[0].q10==7524 || fishq[0].q10==7516 || fishq[0].q10==7526 || fishq[0].q10==7515)//一头一摆
					{
						fish_x05=fishq[4].q4*cos(fishm2.th4*PI/180.0)+(fishq[4].q9*fishq[4].q5-fishq[4].q8*(fishq[4].q6-fishm2.h1))*sin(fishm2.th4*PI/180.0)+fishq[4].q7*(fishq[4].q7*fishq[4].q4+fishq[4].q8*fishq[4].q5+fishq[4].q9*(fishq[4].q6-fishm2.h1))*(1-cos(fishm2.th4*PI/180.0));
						fish_y05=fishq[4].q5*cos(fishm2.th4*PI/180.0)+(fishq[4].q7*(fishq[4].q6-fishm2.h1)-fishq[4].q9*fishq[4].q4)*sin(fishm2.th4*PI/180.0)+fishq[4].q8*(fishq[4].q7*fishq[4].q4+fishq[4].q8*fishq[4].q5+fishq[4].q9*(fishq[4].q6-fishm2.h1))*(1-cos(fishm2.th4*PI/180.0));
						fish_z05=(fishq[4].q6-fishm2.h1)*cos(fishm2.th4*PI/180.0)+(fishq[4].q8*fishq[4].q4-fishq[4].q7*fishq[4].q5)*sin(fishm2.th4*PI/180.0)+fishq[4].q9*(fishq[4].q7*fishq[4].q4+fishq[4].q8*fishq[4].q5+fishq[4].q9*(fishq[4].q6-fishm2.h1))*(1-cos(fishm2.th4*PI/180.0));
						fishm2.cy01=(work_x[fishm2.g54]+work_x[0])*cos(fishm2.th5*PI/180.0)+(fishq[5].q9*fishm2.th2-fishq[5].q8*fishm2.th3)*sin(fishm2.th5*PI/180.0)+fishq[5].q7*(fishq[5].q7*fishm2.th1+fishq[5].q8*fishm2.th2+fishq[5].q9*fishm2.th3)*(1-cos(fishm2.th5*PI/180.0))-fish_x05;
						fishm2.cy02=(work_y[fishm2.g54]+work_y[0])*cos(fishm2.th5*PI/180.0)+(fishq[5].q7*fishm2.th3-fishq[5].q9*fishm2.th1)*sin(fishm2.th5*PI/180.0)+fishq[5].q8*(fishq[5].q7*fishm2.th1+fishq[5].q8*fishm2.th2+fishq[5].q9*fishm2.th3)*(1-cos(fishm2.th5*PI/180.0))-fish_y05;
						fishm2.cy03=(work_z[fishm2.g54]+work_z[0])*cos(fishm2.th5*PI/180.0)+(fishq[5].q8*fishm2.th1-fishq[5].q7*fishm2.th2)*sin(fishm2.th5*PI/180.0)+fishq[5].q9*(fishq[5].q7*fishm2.th1+fishq[5].q8*fishm2.th2+fishq[5].q9*fishm2.th3)*(1-cos(fishm2.th5*PI/180.0))-fish_z05;
					}
					fishm2.cy04=work_a[fishm2.g54]+work_a[0];
					fishm2.cy05=work_b[fishm2.g54]+work_b[0];
					fishm2.cy06=work_c[fishm2.g54]+work_c[0];
					fishm2.cy07=work_d[fishm2.g54]+work_d[0];
					fishm2.cy08=work_e[fishm2.g54]+work_e[0];
					fishm2.cy11=1.0,fishm2.cy12=0.0,fishm2.cy13=0.0;
					fishm2.cy14=0.0,fishm2.cy15=1.0,fishm2.cy16=0.0;
					fishm2.cy17=0.0,fishm2.cy18=0.0,fishm2.cy19=1.0;
				}
				else if(fishm2.g68==69)
				{
					fishm2.cy01=work_x[fishm2.g54]+work_x[0];
					fishm2.cy02=work_y[fishm2.g54]+work_y[0];
					fishm2.cy03=work_z[fishm2.g54]+work_z[0];
					fishm2.cy04=work_a[fishm2.g54]+work_a[0];
					fishm2.cy05=work_b[fishm2.g54]+work_b[0];
					fishm2.cy06=work_c[fishm2.g54]+work_c[0];
					fishm2.cy07=work_d[fishm2.g54]+work_d[0];
					fishm2.cy08=work_e[fishm2.g54]+work_e[0];
					fishm2.cy11=1.0,fishm2.cy12=0.0,fishm2.cy13=0.0;
					fishm2.cy14=0.0,fishm2.cy15=1.0,fishm2.cy16=0.0;
					fishm2.cy17=0.0,fishm2.cy18=0.0,fishm2.cy19=1.0;
				}
				EnableWindow(GetDlgItem(hWnd,1002),TRUE);
				EndDialog(u_Dlg, 0);
				return TRUE;
			}
			else if( LOWORD(w_Param) == IDCANCEL)
			{
				EnableWindow(GetDlgItem(hWnd,1002),TRUE);
				EndDialog(u_Dlg, 0);
				return TRUE;
			}
			break;
		case WM_CLOSE:
			EnableWindow(GetDlgItem(hWnd,1002),TRUE);
			EndDialog(u_Dlg, 0);
			break;
		case WM_QUIT://退出对话框
			EnableWindow(GetDlgItem(hWnd,1002),TRUE);
			EndDialog(u_Dlg, 0);
			break;
	}
	return FALSE;
}
BOOL WINAPI MainuDlgProc3(HWND u_Dlg, UINT u_Msg, WPARAM w_Param, LPARAM l_Param)
{
	switch(u_Msg)
	{
		case WM_INITDIALOG://调用显示对话框的函数之前，用手改变对话框状态。
			char Dlg_name[30];
			SetDlgItemText(u_Dlg,IDC_EDIT1,"1");
			sprintf(Dlg_name,"%.3f",tool_d[1]);
			SetDlgItemText(u_Dlg,IDC_EDIT2,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_r[1]);
			SetDlgItemText(u_Dlg,IDC_EDIT3,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_l[1]);
			SetDlgItemText(u_Dlg,IDC_EDIT4,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_a[1]);
			SetDlgItemText(u_Dlg,IDC_EDIT5,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_b[1]);
			SetDlgItemText(u_Dlg,IDC_EDIT6,Dlg_name);
			
			SetDlgItemText(u_Dlg,IDC_EDIT16,"2");
			sprintf(Dlg_name,"%.3f",tool_d[2]);
			SetDlgItemText(u_Dlg,IDC_EDIT17,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_r[2]);
			SetDlgItemText(u_Dlg,IDC_EDIT18,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_l[2]);
			SetDlgItemText(u_Dlg,IDC_EDIT19,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_a[2]);
			SetDlgItemText(u_Dlg,IDC_EDIT20,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_b[2]);
			SetDlgItemText(u_Dlg,IDC_EDIT21,Dlg_name);
		
			SetDlgItemText(u_Dlg,IDC_EDIT31,"3");
			sprintf(Dlg_name,"%.3f",tool_d[3]);
			SetDlgItemText(u_Dlg,IDC_EDIT32,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_r[3]);
			SetDlgItemText(u_Dlg,IDC_EDIT33,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_l[3]);
			SetDlgItemText(u_Dlg,IDC_EDIT34,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_a[3]);
			SetDlgItemText(u_Dlg,IDC_EDIT35,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_b[3]);
			SetDlgItemText(u_Dlg,IDC_EDIT36,Dlg_name);
			
			SetDlgItemText(u_Dlg,IDC_EDIT46,"4");
			sprintf(Dlg_name,"%.3f",tool_d[4]);
			SetDlgItemText(u_Dlg,IDC_EDIT47,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_r[4]);
			SetDlgItemText(u_Dlg,IDC_EDIT48,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_l[4]);
			SetDlgItemText(u_Dlg,IDC_EDIT49,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_a[4]);
			SetDlgItemText(u_Dlg,IDC_EDIT50,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_b[4]);
			SetDlgItemText(u_Dlg,IDC_EDIT51,Dlg_name);
			
			SetDlgItemText(u_Dlg,IDC_EDIT61,"5");
			sprintf(Dlg_name,"%.3f",tool_d[5]);
			SetDlgItemText(u_Dlg,IDC_EDIT62,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_r[5]);
			SetDlgItemText(u_Dlg,IDC_EDIT63,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_l[5]);
			SetDlgItemText(u_Dlg,IDC_EDIT64,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_a[5]);
			SetDlgItemText(u_Dlg,IDC_EDIT65,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_b[5]);
			SetDlgItemText(u_Dlg,IDC_EDIT66,Dlg_name);
			
			SetDlgItemText(u_Dlg,IDC_EDIT76,"6");
			sprintf(Dlg_name,"%.3f",tool_d[6]);
			SetDlgItemText(u_Dlg,IDC_EDIT77,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_r[6]);
			SetDlgItemText(u_Dlg,IDC_EDIT78,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_l[6]);
			SetDlgItemText(u_Dlg,IDC_EDIT79,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_a[6]);
			SetDlgItemText(u_Dlg,IDC_EDIT80,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_b[6]);
			SetDlgItemText(u_Dlg,IDC_EDIT81,Dlg_name);
			
			SetDlgItemText(u_Dlg,IDC_EDIT91,"7");
			sprintf(Dlg_name,"%.3f",tool_d[7]);
			SetDlgItemText(u_Dlg,IDC_EDIT92,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_r[7]);
			SetDlgItemText(u_Dlg,IDC_EDIT93,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_l[7]);
			SetDlgItemText(u_Dlg,IDC_EDIT94,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_a[7]);
			SetDlgItemText(u_Dlg,IDC_EDIT95,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_b[7]);
			SetDlgItemText(u_Dlg,IDC_EDIT96,Dlg_name);
			
			SetDlgItemText(u_Dlg,IDC_EDIT106,"8");
			sprintf(Dlg_name,"%.3f",tool_d[8]);
			SetDlgItemText(u_Dlg,IDC_EDIT107,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_r[8]);
			SetDlgItemText(u_Dlg,IDC_EDIT108,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_l[8]);
			SetDlgItemText(u_Dlg,IDC_EDIT109,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_a[8]);
			SetDlgItemText(u_Dlg,IDC_EDIT110,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_b[8]);
			SetDlgItemText(u_Dlg,IDC_EDIT111,Dlg_name);

			
			SetDlgItemText(u_Dlg,IDC_EDIT121,"9");
			sprintf(Dlg_name,"%.3f",tool_d[9]);
			SetDlgItemText(u_Dlg,IDC_EDIT122,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_r[9]);
			SetDlgItemText(u_Dlg,IDC_EDIT123,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_l[9]);
			SetDlgItemText(u_Dlg,IDC_EDIT124,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_a[9]);
			SetDlgItemText(u_Dlg,IDC_EDIT125,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_b[9]);
			SetDlgItemText(u_Dlg,IDC_EDIT126,Dlg_name);
			
			SetDlgItemText(u_Dlg,IDC_EDIT136,"10");
			sprintf(Dlg_name,"%.3f",tool_d[10]);
			SetDlgItemText(u_Dlg,IDC_EDIT137,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_r[10]);
			SetDlgItemText(u_Dlg,IDC_EDIT138,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_l[10]);
			SetDlgItemText(u_Dlg,IDC_EDIT139,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_a[10]);
			SetDlgItemText(u_Dlg,IDC_EDIT140,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_b[10]);
			SetDlgItemText(u_Dlg,IDC_EDIT141,Dlg_name);

			
			SetDlgItemText(u_Dlg,IDC_EDIT151,"11");
			sprintf(Dlg_name,"%.3f",tool_d[11]);
			SetDlgItemText(u_Dlg,IDC_EDIT152,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_r[11]);
			SetDlgItemText(u_Dlg,IDC_EDIT153,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_l[11]);
			SetDlgItemText(u_Dlg,IDC_EDIT154,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_a[11]);
			SetDlgItemText(u_Dlg,IDC_EDIT155,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_b[11]);
			SetDlgItemText(u_Dlg,IDC_EDIT156,Dlg_name);
			
			SetDlgItemText(u_Dlg,IDC_EDIT166,"12");
			sprintf(Dlg_name,"%.3f",tool_d[12]);
			SetDlgItemText(u_Dlg,IDC_EDIT167,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_r[12]);
			SetDlgItemText(u_Dlg,IDC_EDIT168,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_l[12]);
			SetDlgItemText(u_Dlg,IDC_EDIT169,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_a[12]);
			SetDlgItemText(u_Dlg,IDC_EDIT170,Dlg_name);
			sprintf(Dlg_name,"%.3f",tool_b[12]);
			SetDlgItemText(u_Dlg,IDC_EDIT171,Dlg_name);

			break;
		case WM_COMMAND://响应窗口消息,本窗口已经创建完毕IDC_BUTTON1
			if( LOWORD(w_Param) == IDOK)//输入
			{
				GetDlgItemText(u_Dlg,IDC_EDIT2,Dlg_name,30);
				tool_d[1]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT3,Dlg_name,30);
				tool_r[1]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT4,Dlg_name,30);
				tool_l[1]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT5,Dlg_name,30);
				tool_a[1]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT6,Dlg_name,30);
				tool_b[1]=atof(Dlg_name);
				
				GetDlgItemText(u_Dlg,IDC_EDIT17,Dlg_name,30);
				tool_d[2]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT18,Dlg_name,30);
				tool_r[2]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT19,Dlg_name,30);
				tool_l[2]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT20,Dlg_name,30);
				tool_a[2]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT21,Dlg_name,30);
				tool_b[2]=atof(Dlg_name);
				
				GetDlgItemText(u_Dlg,IDC_EDIT32,Dlg_name,30);
				tool_d[3]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT33,Dlg_name,30);
				tool_r[3]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT34,Dlg_name,30);
				tool_l[3]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT35,Dlg_name,30);
				tool_a[3]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT36,Dlg_name,30);
				tool_b[3]=atof(Dlg_name);
				
				GetDlgItemText(u_Dlg,IDC_EDIT47,Dlg_name,30);
				tool_d[4]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT48,Dlg_name,30);
				tool_r[4]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT49,Dlg_name,30);
				tool_l[4]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT50,Dlg_name,30);
				tool_a[4]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT51,Dlg_name,30);
				tool_b[4]=atof(Dlg_name);
				
				GetDlgItemText(u_Dlg,IDC_EDIT62,Dlg_name,30);
				tool_d[5]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT63,Dlg_name,30);
				tool_r[5]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT64,Dlg_name,30);
				tool_l[5]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT65,Dlg_name,30);
				tool_a[5]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT66,Dlg_name,30);
				tool_b[5]=atof(Dlg_name);
				
				GetDlgItemText(u_Dlg,IDC_EDIT77,Dlg_name,30);
				tool_d[6]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT78,Dlg_name,30);
				tool_r[6]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT79,Dlg_name,30);
				tool_l[6]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT80,Dlg_name,30);
				tool_a[6]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT81,Dlg_name,30);
				tool_b[6]=atof(Dlg_name);
				
				GetDlgItemText(u_Dlg,IDC_EDIT92,Dlg_name,30);
				tool_d[7]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT93,Dlg_name,30);
				tool_r[7]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT94,Dlg_name,30);
				tool_l[7]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT95,Dlg_name,30);
				tool_a[7]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT96,Dlg_name,30);
				tool_b[7]=atof(Dlg_name);
				
				GetDlgItemText(u_Dlg,IDC_EDIT107,Dlg_name,30);
				tool_d[8]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT108,Dlg_name,30);
				tool_r[8]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT109,Dlg_name,30);
				tool_l[8]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT110,Dlg_name,30);
				tool_a[8]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT111,Dlg_name,30);
				tool_b[8]=atof(Dlg_name);
				
				
				GetDlgItemText(u_Dlg,IDC_EDIT122,Dlg_name,30);
				tool_d[9]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT123,Dlg_name,30);
				tool_r[9]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT124,Dlg_name,30);
				tool_l[9]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT125,Dlg_name,30);
				tool_a[9]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT126,Dlg_name,30);
				tool_b[9]=atof(Dlg_name);
				
				GetDlgItemText(u_Dlg,IDC_EDIT137,Dlg_name,30);
				tool_d[10]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT138,Dlg_name,30);
				tool_r[10]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT139,Dlg_name,30);
				tool_l[10]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT140,Dlg_name,30);
				tool_a[10]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT141,Dlg_name,30);
				tool_b[10]=atof(Dlg_name);
				
				
				GetDlgItemText(u_Dlg,IDC_EDIT152,Dlg_name,30);
				tool_d[11]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT153,Dlg_name,30);
				tool_r[11]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT154,Dlg_name,30);
				tool_l[11]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT155,Dlg_name,30);
				tool_a[11]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT156,Dlg_name,30);
				tool_b[11]=atof(Dlg_name);
				
				GetDlgItemText(u_Dlg,IDC_EDIT167,Dlg_name,30);
				tool_d[12]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT168,Dlg_name,30);
				tool_r[12]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT169,Dlg_name,30);
				tool_l[12]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT170,Dlg_name,30);
				tool_a[12]=atof(Dlg_name);
				GetDlgItemText(u_Dlg,IDC_EDIT171,Dlg_name,30);
				tool_b[12]=atof(Dlg_name);
				EnableWindow(GetDlgItem(hWnd,1003),TRUE);
				EndDialog(u_Dlg, 0);
				return TRUE;
			}
			else if( LOWORD(w_Param) == IDCANCEL)
			{
				EnableWindow(GetDlgItem(hWnd,1003),TRUE);
				EndDialog(u_Dlg, 0);
				return TRUE;
			}
			break;
		case WM_CLOSE:
			EnableWindow(GetDlgItem(hWnd,1003),TRUE);
			EndDialog(u_Dlg, 0);
			break;
		case WM_QUIT://退出对话框
			EnableWindow(GetDlgItem(hWnd,1003),TRUE);
			EndDialog(u_Dlg, 0);
			break;
	}
	return FALSE;
}

BOOL WINAPI MainuDlgProc80(HWND u_Dlg, UINT u_Msg, WPARAM w_Param, LPARAM l_Param)
{
	switch(u_Msg)
	{
		char Dlg_name[30];
		case WM_INITDIALOG://调用显示对话框的函数之前，用手改变对话框状态。
			sprintf(Dlg_name,"%d",fish_ii);
			SetDlgItemText(u_Dlg,IDC_EDIT1,Dlg_name);
			break;
		case WM_COMMAND://响应窗口消息,本窗口已经创建完毕IDC_BUTTON1
			if( LOWORD(w_Param) == IDOK)
			{
				GetDlgItemText(u_Dlg,IDC_EDIT1,Dlg_name,30);
				if(fish1052)
				{
					MessageBox(NULL,"正在运行状态禁止跳转程序!\n单段执行当前程序段结束后可跳转。","跳转错误",MB_OK | MB_ICONINFORMATION);
					break;
				}
				else if(atoi(Dlg_name)<0 || fish_kk<atoi(Dlg_name))
				{
					MessageBox(NULL,"输入数据有误或超出程序段范围!\n请输入一个有效的数值。","跳转错误",MB_OK | MB_ICONINFORMATION);
					break;
				}	
				else   fish_ii=atoi(Dlg_name);
				EndDialog(u_Dlg, 0);
				return TRUE;
			}
			else if( LOWORD(w_Param) == IDCANCEL)//取消
			{
				EndDialog(u_Dlg, 0);
				return TRUE;
			}
			break;
		case WM_CLOSE:
			EndDialog(u_Dlg, 0);
			break;
		case WM_QUIT://退出对话框
			EndDialog(u_Dlg, 0);
			break;
	}
	return FALSE;
}

BOOL WINAPI MainuDlgProc88(HWND u_Dlg, UINT u_Msg, WPARAM w_Param, LPARAM l_Param)
{
	switch(u_Msg)
	{
		char Dlg_name[30],Dlg_text[30];
		case WM_INITDIALOG://调用显示对话框的函数之前，用手改变对话框状态。
				sprintf(Dlg_name,"%.0f",fishm2.ff);
			SetDlgItemText(u_Dlg,IDC_EDIT1,Dlg_name);
			break;
		case WM_COMMAND://响应窗口消息,本窗口已经创建完毕IDC_BUTTON1
			if( LOWORD(w_Param) == IDOK)
			{
				double Dlg_ff;
				GetDlgItemText(u_Dlg,IDC_EDIT1,Dlg_name,30);
				Dlg_ff=atoi(Dlg_name);
				if(Dlg_ff<0 || fishq[0].q12<Dlg_ff)
				{
					sprintf(Dlg_text,"输入数据有误或超出最大移动速度范围!(0-%.0f)\n请输入一个有效的数。",fishq[0].q12);
					MessageBox(NULL,Dlg_text,"进给速度调整错误",MB_OK | MB_ICONINFORMATION);
					break;
				}	
				else
				{
					fish_jgbl=1.0;
					fishm2.ff=Dlg_ff;
				}
				EndDialog(u_Dlg, 0);
				return TRUE;
			}
			else if( LOWORD(w_Param) == IDCANCEL)//取消
			{
				EndDialog(u_Dlg, 0);
				return TRUE;
			}
			break;
		case WM_CLOSE:
			EndDialog(u_Dlg, 0);
			break;
		case WM_QUIT://退出对话框
			EndDialog(u_Dlg, 0);
			break;
	}
	return FALSE;
}

BOOL WINAPI MainuDlgProc89(HWND u_Dlg, UINT u_Msg, WPARAM w_Param, LPARAM l_Param)
{
	switch(u_Msg)
	{
		char Dlg_name[30];
		case WM_INITDIALOG://调用显示对话框的函数之前，用手改变对话框状态。
			sprintf(Dlg_name,"%.0f",fishm2.ss);
			SetDlgItemText(u_Dlg,IDC_EDIT1,Dlg_name);
			break;
		case WM_COMMAND://响应窗口消息,本窗口已经创建完毕IDC_BUTTON1
			if( LOWORD(w_Param) == IDOK)
			{
				double Dlg_ss;
				GetDlgItemText(u_Dlg,IDC_EDIT1,Dlg_name,30);
				Dlg_ss=atoi(Dlg_name);
				if(Dlg_ss<0 || 42000<Dlg_ss)
				{
					MessageBox(NULL,"输入数据有误或超出最大转速范围!(0-42000)\n请输入一个有效的数。","主轴转速调整错误",MB_OK | MB_ICONINFORMATION);
					break;
				}	
				else
				{
					fish_zzbl=1.0;
					fishm2.ss=Dlg_ss;
				}
				EndDialog(u_Dlg, 0);
				return TRUE;
			}
			else if( LOWORD(w_Param) == IDCANCEL)//取消
			{
				EndDialog(u_Dlg, 0);
				return TRUE;
			}
			break;
		case WM_CLOSE:
			EndDialog(u_Dlg, 0);
			break;
		case WM_QUIT://退出对话框
			EndDialog(u_Dlg, 0);
			break;
	}
	return FALSE;
}

BOOL WINAPI MainuDlgProc93(HWND u_Dlg, UINT u_Msg, WPARAM w_Param, LPARAM l_Param)
{
	switch(u_Msg)
	{
		char Dlg_name[30];
		case WM_INITDIALOG://调用显示对话框的函数之前，用手改变对话框状态。
			sprintf(Dlg_name,"%d",fish_i4);
			SetDlgItemText(u_Dlg,IDC_EDIT1,Dlg_name);
			break;
		case WM_COMMAND://响应窗口消息,本窗口已经创建完毕IDC_BUTTON1
			if( LOWORD(w_Param) == IDOK)
			{
				double Dlg_jj;
				GetDlgItemText(u_Dlg,IDC_EDIT1,Dlg_name,30);
				Dlg_jj=atoi(Dlg_name);
				if(Dlg_jj<1 || 10000<Dlg_jj)
				{
					MessageBox(NULL,"输入数据有误或超出最大显示范围!(0-10000)\n请输入一个有效的数。","主轴转速调整错误",MB_OK | MB_ICONINFORMATION);
					break;
				}	
				else			fish_i4=Dlg_jj;
				EndDialog(u_Dlg, 0);
				return TRUE;
			}
			else if( LOWORD(w_Param) == IDCANCEL)//取消
			{
				EndDialog(u_Dlg, 0);
				return TRUE;
			}
			break;
		case WM_CLOSE:
			EndDialog(u_Dlg, 0);
			break;
		case WM_QUIT://退出对话框
			EndDialog(u_Dlg, 0);
			break;
	}
	return FALSE;
}