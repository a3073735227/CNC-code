#include "usbcncGM.h"
////////////////////////////////////////////////////
DWORD WINAPI Fun1Proc(  LPVOID lpParameter  )//线程1
{
	while(fish1010)
	{
		while(fish1052 && fish_ii < fish_kk && fish_errer==0) 
		{
			fishq[0].q1 = fishq[0].q1 & 31;
			fish_errer=usbcncGOTO(fishg[fish_ii],TRUE);//执行动作
			if(fish1054 || fish_errer!=0)//程序报警
				goto flagl1;
			fish_ii++;
			if(fish1058)//单段执行
			{
				fish1052=FALSE;//允许选择程序段
				fish1053=FALSE;//程序暂停
				while(!fish1053 && fish1050==0)
				{
					if(fish1054)//程序复位
						goto flagl1;
					usbcnc_G04(100);
				}
			}
		}
		if(!fish1053 && fish1050==1)//手动操作
		{
			fishq[0].q1 = fishq[0].q1 & 31;	//重置状态位
			fish_wparam3=fish_wparam1;		//保存当前按键
			while(fish_wparam3!=0 && fish1050==1 && fish_errer<=999) //键没松开
			{
				//加减速控制
				if(fish_wparam3==fish_wparam1 && fish_feed<fishq[0].q12*fish_jgbl/2.0)
					fish_feed=fish_feed+fishq[0].q13;	//加速
				else if(fish_feed>fishq[0].q13)
					fish_feed=fish_feed-fishq[0].q13;	//减速
				else if(fish_feed<fishq[0].q13)
				{
					fish_feed=0;						//停止
					fish_wparam3=0;						//模拟按键松开，结束循环
				}
				
				//轴运动控制
				if(fish_wparam3==1 && fish_errer!=101)//按下d键时且未超程时
					fishm2.th1=fishm2.th1+fishq[0].q11*fish_feed/fishq[0].q14;
				else if(fish_wparam3==-1 && fish_errer!=100)//按下a键时
					fishm2.th1=fishm2.th1-fishq[0].q11*fish_feed/fishq[0].q14;
				else if(fish_wparam3==2 && fish_errer!=103)//按下w键时
					fishm2.th2=fishm2.th2+fishq[0].q11*fish_feed/fishq[0].q14;
				else if(fish_wparam3==-2 && fish_errer!=102)//按下s键时
					fishm2.th2=fishm2.th2-fishq[0].q11*fish_feed/fishq[0].q14;
				else if(fish_wparam3==3 && fish_errer!=105)//按下q键时
					fishm2.th3=fishm2.th3+fishq[0].q11*fish_feed/fishq[0].q14;
				else if(fish_wparam3==-3 && fish_errer!=104)//按下z键时
					fishm2.th3=fishm2.th3-fishq[0].q11*fish_feed/fishq[0].q14;
				else if(fish_wparam3==4 && fish_errer!=107)//按下e键时
					fishm2.th4=fishm2.th4+fishq[0].q11*fish_feed/fishq[0].q14;
				else if(fish_wparam3==-4 && fish_errer!=106)//按下c键时
					fishm2.th4=fishm2.th4-fishq[0].q11*fish_feed/fishq[0].q14;
				else if(fish_wparam3==5 && fish_errer!=109)//按下f键时
					fishm2.th5=fishm2.th5+fishq[0].q11*fish_feed/fishq[0].q14;
				else if(fish_wparam3==-5 && fish_errer!=108)//按下g键时
					fishm2.th5=fishm2.th5-fishq[0].q11*fish_feed/fishq[0].q14;
				else if(fish_wparam3==6 && fish_errer!=111)//按下j键时
					fishm2.th6=fishm2.th6+fishq[0].q11*fish_feed/fishq[0].q14;
				else if(fish_wparam3==-6 && fish_errer!=110)//按下l键时
					fishm2.th6=fishm2.th6-fishq[0].q11*fish_feed/fishq[0].q14;
				else if(fish_wparam3==7 && fish_errer!=113)//按下i键时
					fishm2.th7=fishm2.th7+fishq[0].q11*fish_feed/fishq[0].q14;
				else if(fish_wparam3==-7 && fish_errer!=112)//按下k键时
					fishm2.th7=fishm2.th7-fishq[0].q11*fish_feed/fishq[0].q14;
				else if(fish_wparam3==8 && fish_errer!=115)//按下u键时
					fishm2.th8=fishm2.th8+fishq[0].q11*fish_feed/fishq[0].q14;
				else if(fish_wparam3==-8 && fish_errer!=114)//按下m键时
					fishm2.th8=fishm2.th8-fishq[0].q11*fish_feed/fishq[0].q14;
				usbcncpath();
			}
		}
		else if(!fish1053 && fish1050==2)//手轮
		{
			fishq[0].q1 =fishq[0].q1 & 31 | 32;
			while(fish1050==2 && fish_errer<=999)//保持手轮模式
			{
				if(fish_feed>fishq[0].q12)
					fish_feed=fishq[0].q12;
				else if(fish_feed<0)
					fish_feed=0.0;
				else if(fabs(fish_sl)<fish_feed*fish_feed*fishq[0].q11/fishq[0].q15/20000.0)
					fish_feed=fish_feed-fishq[0].q15*fish_jgbl;		//手轮位移量过小，减速
				else if(fabs(fish_sl)>fish_feed*fish_feed*fishq[0].q11/fishq[0].q15/20000.0)
					fish_feed=fish_feed+fishq[0].q15*fish_jgbl;		//手轮位移量过大，加速
				if(fish_wparam2==1 || fish_wparam2==-1)//按下a或d键时，1轴
				{
					if(fish_sl-fishq[0].q11*fish_feed/fishq[0].q14>0 && fish_errer!=101)
					{
						fish_sl=fish_sl-fishq[0].q11*fish_feed/fishq[0].q14;		//消耗手轮位移量
						fishm2.th1=fishm2.th1+fishq[0].q11*fish_feed/fishq[0].q14;	//1轴移动
						fish_x07=fishm2.th1;		//？
					}
					else if(fish_sl+fishq[0].q11*fish_feed/fishq[0].q14<0 && fish_errer!=100)
					{
						fish_sl=fish_sl+fishq[0].q11*fish_feed/fishq[0].q14;
						fishm2.th1=fishm2.th1-fishq[0].q11*fish_feed/fishq[0].q14;
						fish_x07=fishm2.th1;
					}
					else fish_sl=0;//当超程时手轮信号清空
				}
				else if(fish_wparam2==2 || fish_wparam2==-2)//按下w或s键时
				{
					if(fish_sl-fishq[0].q11*fish_feed/fishq[0].q14>0 && fish_errer!=103)
					{
						fish_sl=fish_sl-fishq[0].q11*fish_feed/fishq[0].q14;
						fishm2.th2=fishm2.th2+fishq[0].q11*fish_feed/fishq[0].q14;
					}
					else if(fish_sl+fishq[0].q11*fish_feed/fishq[0].q14<0 && fish_errer!=102)
					{
						fish_sl=fish_sl+fishq[0].q11*fish_feed/fishq[0].q14;
						fishm2.th2=fishm2.th2-fishq[0].q11*fish_feed/fishq[0].q14;
					}
					else fish_sl=0;//当超程时手轮信号清空
				}
				else if(fish_wparam2==3 || fish_wparam2==-3)//按下q或z键时
				{
					if(fish_sl-fishq[0].q11*fish_feed/fishq[0].q14>0 && fish_errer!=105)
					{
						fish_sl=fish_sl-fishq[0].q11*fish_feed/fishq[0].q14;
						fishm2.th3=fishm2.th3+fishq[0].q11*fish_feed/fishq[0].q14;
					}
					else if(fish_sl+fishq[0].q11*fish_feed/fishq[0].q14<0 && fish_errer!=104)
					{
						fish_sl=fish_sl+fishq[0].q11*fish_feed/fishq[0].q14;
						fishm2.th3=fishm2.th3-fishq[0].q11*fish_feed/fishq[0].q14;
					}
					else fish_sl=0;//当超程时手轮信号清空
				}
				else if(fish_wparam2==4 || fish_wparam2==-4)//按下e或c键时
				{
					if(fish_sl-fishq[0].q11*fish_feed/fishq[0].q14>0 && fish_errer!=107)
					{
						fish_sl=fish_sl-fishq[0].q11*fish_feed/fishq[0].q14;
						fishm2.th4=fishm2.th4+fishq[0].q11*fish_feed/fishq[0].q14;
					}
					else if(fish_sl+fishq[0].q11*fish_feed/fishq[0].q14<0 && fish_errer!=106)
					{
						fish_sl=fish_sl+fishq[0].q11*fish_feed/fishq[0].q14;
						fishm2.th4=fishm2.th4-fishq[0].q11*fish_feed/fishq[0].q14;
					}
					else fish_sl=0;//当超程时手轮信号清空
				}
				else if(fish_wparam2==5 || fish_wparam2==-5)//按下f或g键时
				{
					if(fish_sl-fishq[0].q11*fish_feed/fishq[0].q14>0 && fish_errer!=109)
					{
						fish_sl=fish_sl-fishq[0].q11*fish_feed/fishq[0].q14;
						fishm2.th5=fishm2.th5+fishq[0].q11*fish_feed/fishq[0].q14;
					}
					else if(fish_sl+fishq[0].q11*fish_feed/fishq[0].q14<0 && fish_errer!=108)
					{
						fish_sl=fish_sl+fishq[0].q11*fish_feed/fishq[0].q14;
						fishm2.th5=fishm2.th5-fishq[0].q11*fish_feed/fishq[0].q14;
					}
					else fish_sl=0;//当超程时手轮信号清空
				}
				else if(fish_wparam2==6 || fish_wparam2==-6)//按下j或l键时
				{
					if(fish_sl-fishq[0].q11*fish_feed/fishq[0].q14>0 && fish_errer!=111)
					{
						fish_sl=fish_sl-fishq[0].q11*fish_feed/fishq[0].q14;
						fishm2.th6=fishm2.th6+fishq[0].q11*fish_feed/fishq[0].q14;
					}
					else if(fish_sl+fishq[0].q11*fish_feed/fishq[0].q14<0 && fish_errer!=110)
					{
						fish_sl=fish_sl+fishq[0].q11*fish_feed/fishq[0].q14;
						fishm2.th6=fishm2.th6-fishq[0].q11*fish_feed/fishq[0].q14;
					}
					else fish_sl=0;//当超程时手轮信号清空
				}
				else if(fish_wparam2==7 || fish_wparam2==-7)//按下i或k键时
				{
					if(fish_sl-fishq[0].q11*fish_feed/fishq[0].q14>0 && fish_errer!=113)
					{
						fish_sl=fish_sl-fishq[0].q11*fish_feed/fishq[0].q14;
						fishm2.th7=fishm2.th7+fishq[0].q11*fish_feed/fishq[0].q14;
					}
					else if(fish_sl+fishq[0].q11*fish_feed/fishq[0].q14<0 && fish_errer!=112)
					{
						fish_sl=fish_sl+fishq[0].q11*fish_feed/fishq[0].q14;
						fishm2.th7=fishm2.th7-fishq[0].q11*fish_feed/fishq[0].q14;
					}
					else fish_sl=0;//当超程时手轮信号清空
				}
				else if(fish_wparam2==8 || fish_wparam2==-8)//按下u或m键时
				{
					if(fish_sl-fishq[0].q11*fish_feed/fishq[0].q14>0 && fish_errer!=115)
					{
						fish_sl=fish_sl-fishq[0].q11*fish_feed/fishq[0].q14;
						fishm2.th8=fishm2.th8+fishq[0].q11*fish_feed/fishq[0].q14;
					}
					else if(fish_sl+fishq[0].q11*fish_feed/fishq[0].q14<0 && fish_errer!=114)
					{
						fish_sl=fish_sl+fishq[0].q11*fish_feed/fishq[0].q14;
						fishm2.th8=fishm2.th8-fishq[0].q11*fish_feed/fishq[0].q14;
					}
					else fish_sl=0;//当超程时手轮信号清空
				}
				usbcncpath();
			}
		}
		else if(!fish1053 && fish1050==8 && fish_errer==0)//回零
		{
			fishq[0].q1 = fishq[0].q1 & 31 | 64;//设置回零状态位
			fishm1=fishm2;
			fish_feed=0;
			fishm2.TCPM=FALSE;
			double fish_x12=0.0,fish_y12=0.0,fish_z12=0.0,fish_a12=0.0,fish_b12=0.0,fish_c12=0.0,fish_d12=0.0,fish_e12=0.0;//各轴移动速度
			while(fish1050==8 && fish_errer==0)//保持回零模式
			{
				if(zroe_x && (fishq[1].q19==1 || fishq[1].q19==-1))//DA键
				{
					if(zroe_x==1)
					{
						if(recbuf[8] & fishq[1].q10)	//检测到零点开关信号
							zroe_x=2;
						else if(fish_x12<fishq[1].q12*fish_jgbl/4.0)//开始回零，加速
							fish_x12=fish_x12+fishq[1].q13;
						else if(fish_x12>fishq[1].q12*fish_jgbl/4.0)//回零过快，减速
							fish_x12=fish_x12-fishq[1].q13;
					}
					else if(zroe_x==2)
					{
						if((recbuf[8] & fishq[1].q10)==0)
							zroe_x=3;
						else if(fish_x12>-fishq[1].q17)//第一次按下开关，减速并反向
							fish_x12=fish_x12-fishq[1].q13;
						else if(fish_x12<-fishq[1].q17)//减速完成
							fish_x12=fish_x12+fishq[1].q13;
					}
					else if(zroe_x==3)
					{
						if(fish_x12<fishq[1].q18)//第一次松开开关并过快，减速并反向
							fish_x12=fish_x12+fishq[1].q13;
						else if(fish_x12<fishq[1].q18)//减速完成
							fish_x12=fish_x12-fishq[1].q13;
					}

					if(fishq[1].q19==1)//按下i键时
						fishm2.th1=fishm2.th1+fishq[0].q11*fish_x12/fishq[0].q14;
					else if(fishq[1].q19==-1)//按下k键时
						fishm2.th1=fishm2.th1-fishq[0].q11*fish_x12/fishq[0].q14;
					if(recbuf[1] & fishq[1].q10)//到位时
					{
						zroe_x=0;
						fishm2.th1=fishq[1].q51,fishq[1].q50=fishq[1].q51,fish_x12=0.0;
					}
				}
				
				if(zroe_y && (fishq[2].q19==1 || fishq[2].q19==-1))//WS键
				{
					if(zroe_y==1)
					{
						if(recbuf[8] & fishq[2].q10)
							zroe_y=2;
						else if(fish_y12<fishq[2].q12*fish_jgbl/4.0)//开始回零，加速
							fish_y12=fish_y12+fishq[2].q13;
						else if(fish_y12>fishq[2].q12*fish_jgbl/4.0)//回零过快，减速
							fish_y12=fish_y12-fishq[2].q13;
					}
					else if(zroe_y==2)
					{
						if((recbuf[8] & fishq[2].q10)==0)
							zroe_y=3;
						else if(fish_y12>-fishq[2].q17)//第一次按下开关，减速并反向
							fish_y12=fish_y12-fishq[2].q13;
						else if(fish_y12<-fishq[2].q17)//减速完成
							fish_y12=fish_y12+fishq[2].q13;
					}
					else if(zroe_y==3)
					{
						if(fish_y12<fishq[2].q18)//第一次松开开关并过快，减速并反向
							fish_y12=fish_y12+fishq[2].q13;
						else if(fish_y12<fishq[2].q18)//减速完成
							fish_y12=fish_y12-fishq[2].q13;
					}

					if(fishq[2].q19==1)//按下i键时
						fishm2.th2=fishm2.th2+fishq[0].q11*fish_y12/fishq[0].q14;
					else if(fishq[2].q19==-1)//按下k键时
						fishm2.th2=fishm2.th2-fishq[0].q11*fish_y12/fishq[0].q14;
					if(recbuf[1] & fishq[2].q10)//到位时
					{
						zroe_y=0;
						fishm2.th2=fishq[2].q51,fishq[2].q50=fishq[2].q51,fish_y12=0.0;
					}
				}
				
				if(zroe_z && (fishq[3].q19==1 || fishq[3].q19==-1))//QZ键
				{
					if(zroe_z==1)
					{
						if(recbuf[8] & fishq[3].q10)
							zroe_z=2;
						else if(fish_z12<fishq[3].q12*fish_jgbl/4.0)//开始回零，加速
							fish_z12=fish_z12+fishq[3].q13;
						else if(fish_z12>fishq[3].q12*fish_jgbl/4.0)//回零过快，减速
							fish_z12=fish_z12-fishq[3].q13;
					}
					else if(zroe_z==2)
					{
						if((recbuf[8] & fishq[3].q10)==0)
							zroe_z=3;
						else if(fish_z12>-fishq[3].q17)//第一次按下开关，减速并反向
							fish_z12=fish_z12-fishq[3].q13;
						else if(fish_z12<-fishq[3].q17)//减速完成
							fish_z12=fish_z12+fishq[3].q13;
					}
					else if(zroe_z==3)
					{
						if(fish_z12<fishq[3].q18)//第一次松开开关并过快，减速并反向
							fish_z12=fish_z12+fishq[3].q13;
						else if(fish_z12<fishq[3].q18)//减速完成
							fish_z12=fish_z12-fishq[3].q13;
					}

					if(fishq[3].q19==1)//按下i键时
						fishm2.th3=fishm2.th3+fishq[0].q11*fish_z12/fishq[0].q14;
					else if(fishq[3].q19==-1)//按下k键时
						fishm2.th3=fishm2.th3-fishq[0].q11*fish_z12/fishq[0].q14;
					if(recbuf[1] & fishq[3].q10)//到位时
					{
						zroe_z=0;
						fishm2.th3=fishq[3].q51,fishq[3].q50=fishq[3].q51,fish_z12=0.0;
					}
				}
				
				if(zroe_a && (fishq[4].q19==1 || fishq[4].q19==-1))//EC键
				{
					if(zroe_a==1)
					{
						if(recbuf[8] & fishq[4].q10)
							zroe_a=2;
						else if(fish_a12<fishq[4].q12*fish_jgbl/4.0)//开始回零，加速
							fish_a12=fish_a12+fishq[4].q13;
						else if(fish_a12>fishq[4].q12*fish_jgbl/4.0)//回零过快，减速
							fish_a12=fish_a12-fishq[4].q13;
					}
					else if(zroe_a==2)
					{
						if((recbuf[8] & fishq[4].q10)==0)
							zroe_a=3;
						else if(fish_a12>-fishq[4].q17)//第一次按下开关，减速并反向
							fish_a12=fish_a12-fishq[4].q13;
						else if(fish_a12<-fishq[4].q17)//减速完成
							fish_a12=fish_a12+fishq[4].q13;
					}
					else if(zroe_a==3)
					{
						if(fish_a12<fishq[4].q18)//第一次松开开关并过快，减速并反向
							fish_a12=fish_a12+fishq[4].q13;
						else if(fish_a12<fishq[4].q18)//减速完成
							fish_a12=fish_a12-fishq[4].q13;
					}

					if(fishq[4].q19==1)//按下i键时
						fishm2.th4=fishm2.th4+fishq[0].q11*fish_a12/fishq[0].q14;
					else if(fishq[4].q19==-1)//按下k键时
						fishm2.th4=fishm2.th4-fishq[0].q11*fish_a12/fishq[0].q14;
					if(recbuf[1] & fishq[4].q10)//到位时
					{
						zroe_a=0;
						fishm2.th4=fishq[4].q51,fishq[4].q50=fishq[4].q51,fish_a12=0.0;
					}
				}
				
				if(zroe_b && (fishq[5].q19==1 || fishq[5].q19==-1))//GF键
				{
					if(zroe_b==1)
					{
						if(recbuf[8] & fishq[5].q10)
							zroe_b=2;
						else if(fish_b12<fishq[5].q12*fish_jgbl/4.0)//开始回零，加速
							fish_b12=fish_b12+fishq[5].q13;
						else if(fish_b12>fishq[5].q12*fish_jgbl/4.0)//回零过快，减速
							fish_b12=fish_b12-fishq[5].q13;
					}
					else if(zroe_b==2)
					{
						if((recbuf[8] & fishq[5].q10)==0)
							zroe_b=3;
						else if(fish_b12>-fishq[5].q17)//第一次按下开关，减速并反向
							fish_b12=fish_b12-fishq[5].q13;
						else if(fish_b12<-fishq[5].q17)//减速完成
							fish_b12=fish_b12+fishq[5].q13;
					}
					else if(zroe_b==3)
					{
						if(fish_b12<fishq[5].q18)//第一次松开开关并过快，减速并反向
							fish_b12=fish_b12+fishq[5].q13;
						else if(fish_b12<fishq[5].q18)//减速完成
							fish_b12=fish_b12-fishq[5].q13;
					}

					if(fishq[5].q19==1)//按下i键时
						fishm2.th5=fishm2.th5+fishq[0].q11*fish_b12/fishq[0].q14;
					else if(fishq[5].q19==-1)//按下k键时
						fishm2.th5=fishm2.th5-fishq[0].q11*fish_b12/fishq[0].q14;
					if(recbuf[1] & fishq[5].q10)//到位时
					{
						zroe_b=0;
						fishm2.th5=fishq[5].q51,fishq[5].q50=fishq[5].q51,fish_b12=0.0;
					}
				}
				
				if(zroe_c && (fishq[6].q19==1 || fishq[6].q19==-1))//JL键
				{
					if(zroe_c==1)
					{
						if(recbuf[8] & fishq[6].q10)
							zroe_c=2;
						else if(fish_c12<fishq[6].q12*fish_jgbl/4.0)//开始回零，加速
							fish_c12=fish_c12+fishq[6].q13;
						else if(fish_c12>fishq[6].q12*fish_jgbl/4.0)//回零过快，减速
							fish_c12=fish_c12-fishq[6].q13;
					}
					else if(zroe_c==2)
					{
						if((recbuf[8] & fishq[6].q10)==0)
							zroe_c=3;
						else if(fish_c12>-fishq[6].q17)//第一次按下开关，减速并反向
							fish_c12=fish_c12-fishq[6].q13;
						else if(fish_c12<-fishq[6].q17)//减速完成
							fish_c12=fish_c12+fishq[6].q13;
					}
					else if(zroe_c==3)
					{
						if(fish_c12<fishq[6].q18)//第一次松开开关并过快，减速并反向
							fish_c12=fish_c12+fishq[6].q13;
						else if(fish_c12<fishq[6].q18)//减速完成
							fish_c12=fish_c12-fishq[6].q13;
					}

					if(fishq[6].q19==1)//按下i键时
						fishm2.th6=fishm2.th6+fishq[0].q11*fish_c12/fishq[0].q14;
					else if(fishq[6].q19==-1)//按下k键时
						fishm2.th6=fishm2.th6-fishq[0].q11*fish_c12/fishq[0].q14;
					if(recbuf[1] & fishq[6].q10)//到位时
					{
						zroe_c=0;
						fishm2.th6=fishq[6].q51,fishq[6].q50=fishq[6].q51,fish_c12=0.0;
					}
				}
				
				if(zroe_d && (fishq[7].q19==1 || fishq[7].q19==-1))//IK键
				{
					if(zroe_d==1)
					{
						if(recbuf[8] & fishq[7].q10)
							zroe_d=2;
						else if(fish_d12<fishq[7].q12*fish_jgbl/4.0)//开始回零，加速
							fish_d12=fish_d12+fishq[7].q13;
						else if(fish_d12>fishq[7].q12*fish_jgbl/4.0)//回零过快，减速
							fish_d12=fish_d12-fishq[7].q13;
					}
					else if(zroe_d==2)
					{
						if((recbuf[8] & fishq[7].q10)==0)
							zroe_d=3;
						else if(fish_d12>-fishq[7].q17)//第一次按下开关，减速并反向
							fish_d12=fish_d12-fishq[7].q13;
						else if(fish_d12<-fishq[7].q17)//减速完成
							fish_d12=fish_d12+fishq[7].q13;
					}
					else if(zroe_d==3)
					{
						if(fish_d12<fishq[7].q18)//第一次松开开关并过快，减速并反向
							fish_d12=fish_d12+fishq[7].q13;
						else if(fish_d12<fishq[7].q18)//减速完成
							fish_d12=fish_d12-fishq[7].q13;
					}

					if(fishq[7].q19==1)//按下i键时
						fishm2.th7=fishm2.th7+fishq[0].q11*fish_d12/fishq[0].q14;
					else if(fishq[7].q19==-1)//按下k键时
						fishm2.th7=fishm2.th7-fishq[0].q11*fish_d12/fishq[0].q14;
					if(recbuf[1] & fishq[7].q10)//到位时
					{
						zroe_d=0;
						fishm2.th7=fishq[7].q51,fishq[7].q50=fishq[7].q51,fish_d12=0.0;
					}
				}

				if(zroe_e && (fishq[8].q19==1 || fishq[8].q19==-1))//UM键
				{
					if(zroe_e==1)
					{
						if(recbuf[8] & fishq[8].q10)
							zroe_e=2;
						else if(fish_e12<fishq[8].q12*fish_jgbl/4.0)//开始回零，加速
							fish_e12=fish_e12+fishq[8].q13;
						else if(fish_e12>fishq[8].q12*fish_jgbl/4.0)//回零过快，减速
							fish_e12=fish_e12-fishq[8].q13;
					}
					else if(zroe_e==2)
					{
						if((recbuf[8] & fishq[8].q10)==0)
							zroe_e=3;
						else if(fish_e12>-fishq[8].q17)//第一次按下开关，减速并反向
							fish_e12=fish_e12-fishq[8].q13;
						else if(fish_e12<-fishq[8].q17)//减速完成
							fish_e12=fish_e12+fishq[8].q13;
					}
					else if(zroe_e==3)
					{
						if(fish_e12<fishq[8].q18)//第一次松开开关并过快，减速并反向
							fish_e12=fish_e12+fishq[8].q13;
						else if(fish_e12<fishq[8].q18)//减速完成
							fish_e12=fish_e12-fishq[8].q13;
					}

					if(fishq[8].q19==1)//按下i键时
						fishm2.th8=fishm2.th8+fishq[0].q11*fish_e12/fishq[0].q14;
					else if(fishq[8].q19==-1)//按下k键时
						fishm2.th8=fishm2.th8-fishq[0].q11*fish_e12/fishq[0].q14;
					if(recbuf[1] & fishq[8].q10)//到位时
					{
						zroe_e=0;
						fishm2.th8=fishq[8].q51,fishq[8].q50=fishq[8].q51,fish_e12=0.0;
					}
				}
				
				fish_feed=sqrt(fish_x12*fish_x12+fish_y12*fish_y12+fish_z12*fish_z12+fish_a12*fish_a12+fish_b12*fish_b12+fish_c12*fish_c12+fish_d12*fish_d12+fish_e12*fish_e12);
				
				usbcncpath();
				if(fish1054 && fish_feed==0)//程序复位
				{
					zroe_x=0,zroe_y=0,zroe_z=0,zroe_a=0,zroe_b=0,zroe_c=0,zroe_d=0,zroe_e=0;//取消所有轴回零
					fish_x12=0.0,fish_y12=0.0,fish_z12=0.0,fish_a12=0.0,fish_b12=0.0,fish_c12=0.0,fish_d12=0.0,fish_e12=0.0;//各轴移动速度
					fish1054=FALSE;
				}
			}	
		}
		else if(!fish1053 && fish1050==9 && fish_errer==0)//测量刀长
		{
			usbcnc_M61();
			fish1050=1;//返回手动
		}
flagl1:
		while(fish_da<DataL-6)//将最后补发的脉冲
			sendbuf[fish_da++]=0;
		sendbuf[DataL-6]=char(fish_da>>8);
		sendbuf[DataL-5]=char(fish_da);	
		if(fishm2.ss/12000*fish_zzbl*127.5*0.57>255)
			sendbuf[DataL-4] =0;//"0"是最高转速
		else
			sendbuf[DataL-4] =255-fishm2.ss/12000*fish_zzbl*127.5*0.57;
		sendbuf[DataL-3] =fish1061+fish1062+fish1063+fish1064+fish1065+fish1066+fish1067+fish1068;
		sendbuf[DataL-2]=char(fishq[0].q19/10000);
		sendbuf[DataL-1]=fishq[0].q1;		//状态位信息
		while(DataL!=zyUSB_WriteData(3,sendbuf,DataL,500))//若发送失败 请再次补发信号
		{
			fish_errer=1001;
			Sleep(100);
		}
		zyUSB_ReadData(2,recbuf,sizeof(recbuf),300);
		if(fish_errer==1001) fish_errer=0;
		if(fish1050==2)
		{
			fish_wparam2=recbuf[20];
			if(recbuf[21]==2 && fish_jg20!=2)
			{
				fish_jgbl=0.02;
				fish_jg20=2;
			}
			else if(recbuf[21]==10 && fish_jg20!=10)
			{
				fish_jgbl=0.1;
				fish_jg20=10;
			}
			else if(recbuf[21]==100 && fish_jg20!=100)
			{
				fish_jgbl=1.0;
				fish_jg20=100;
			}
			if(recbuf[20]!=0 && recbuf[19]!=0)
			{	
				if(recbuf[19]<128 && fish_sl>=0)
					fish_sl=fish_sl+0.1*fish_jgbl*recbuf[19];
				else if(recbuf[19]>128 && fish_sl<=0)
					fish_sl=fish_sl+0.1*fish_jgbl*(recbuf[19]-256);
			}
		}
		if(recbuf[18]==1)			fish_errer=1006;
		else if(recbuf[15]==1)		fish_errer=1005;
		fish_da=1;
		sendbuf[0]=fish_fx;

		
		if(fish1054)
		{
			fish1054=FALSE;
			fish_ii=0;
		}
		if(fish_errer==9999) fish_errer=0;
		fish_feed=0;
		Sleep(100);
	}
	return 0;
}
