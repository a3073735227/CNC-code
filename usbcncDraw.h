#define   _WIN32_WINDOWS   0x0410//鼠标滚轮控件
#include <windows.h>		// Windows的头文件
#include <gl\gl.h>			// 包含最新的gl.h,glu.h库
#include <gl\glu.h>			// Header File For The GLu32 Library
#include <gl\glaux.h>		// 包含OpenGL实用库
#include <gl\glut.h>		//实用工具库
#include "zyUSBDev.h"       //usbdma头文件
#include "zyUSBDevAdv.h"    //usbdma-64头文件
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <math.h>
#include <shellapi.h>
#include "resource.h"//资源文件头文件

#define  PI    3.14159265358979323846264338327950288419716939937510
#define  DataL 4196     /* 定义DMA传输的长度7268*/
unsigned char sendbuf[DataL];//发送;DataL-6:fish_da高8位；DataL-5:fish_da低8位；DataL-4:主轴进给速率；DataL-3:继电器之和
unsigned char recbuf[129];	//接收 数据数组
bool     fish_usb64=TRUE; ///  是否64位
////////////////////////////////////////////////////////////////////////////////
double fish_x05=0.0,fish_y05=0.0,fish_z05=0.0,fish_a05=0.0,fish_b05=0.0,fish_c05=0.0,fish_d05=0.0,fish_e05=0.0;//
double fish_x06=0.0,fish_y06=0.0,fish_z06=0.0,fish_a06=0.0,fish_b06=0.0,fish_c06=0.0,fish_d06=0.0,fish_e06=0.0;//
double fish_x07=0.0,fish_y07=0.0,fish_z07=0.0,fish_a07=0.0,fish_b07=0.0,fish_c07=0.0,fish_d07=0.0,fish_e07=0.0;//理论RTCP坐标
double fish_x08=0.0,fish_y08=0.0,fish_z08=0.0,fish_a08=0.0,fish_b08=0.0,fish_c08=0.0,fish_d08=0.0,fish_e08=0.0;//临时计算
double fish_x10=0.0,fish_y10=0.0,fish_z10=0.0,fish_a10=0.0,fish_b10=0.0,fish_c10=0.0,fish_d10=0.0,fish_e10=0.0;//相对基准坐标
char   zroe_x=0,zroe_y=0,zroe_z=0,zroe_a=0,zroe_b=0,zroe_c=0,zroe_d=0,zroe_e=0;//回零到位
////////////////////////////////////////////////////////////////////////////////
bool fish1010=TRUE,fish1020=TRUE,fish1055=FALSE,fish1057=FALSE;
bool fish1058=FALSE;	//单端执行模式
bool fish1059=TRUE;	//跳跃使能F：跳过
bool fish1052=FALSE;	//F:允许手动选择执行程序段；T:禁止手动选择
bool fish1053=FALSE;	//F:程序现处于暂停状态；T:程序运行
bool fish1054=FALSE;	//急停
int fish_wparam1=0,fish_wparam2=0,fish_wparam3=0;//手动与回零按键（1是按键实时输入）
int fish1050=1;//模式（0自动,1手动,2手轮,8回零）
int fish_o1=0,fish_o2=0,oeed1=0,oeed2=0,fish_errer=0;//模式、工装数、报警号
char fish_buf[256],fish_900[256],oeed[1000][60],fish_tt;
int iDraw0,iDraw1,iDraw2,iDraw3,iDraw4,iDraw5,iDraw6,iDraw7,iDraw8,iDraw9;
char Name_Draw0[120],f_nbmp[256];
double fish_goto=0.0,reed1=0.0,reed2=0.0;//reed1:直线插补运动进度；G02/G03插补时计算的临时角度

double tool_d[13],tool_r[13],tool_l[13],tool_a[13],tool_b[13];//刀具表信息
double work_x[8],work_y[8],work_z[8],work_a[8],work_b[8],work_c[8],work_d[8],work_e[8];//工件坐标系
double tool_xA[13],tool_yA[13],tool_zA[13],tool_aA[13],tool_bA[13],tool_cA[13],tool_uA[13],tool_vA[13];//换刀A位置
double tool_xB[13],tool_yB[13],tool_zB[13],tool_aB[13],tool_bB[13],tool_cB[13],tool_uB[13],tool_vB[13];//换刀B位置
double tool_xC[13],tool_yC[13],tool_zC[13],tool_aC[13],tool_bC[13],tool_cC[13],tool_uC[13],tool_vC[13];//换刀C位置
double fish_jgbl=1.0,fish_zzbl=1.0,fish_feed=0.0;//初始脉冲屏率  进给主轴倍率

double fishg83x=0.00000012,fishg83y=0.00000012,fishg83z=0.00000012,fishg83a=0.00000012,fishg83b=0.00000012,fishg83c=0.00000012,fishg83d=0.00000012,fishg83e=0.00000012;
double fishg83zz,fishg83r=0.00000012,fishg83p=0.00000012,fishg83q=0.00000012,fishg83l=0.00000012;
unsigned int fish1016=0;
double fish_time1=0.0,fish_time2=0.0,fish_time3=0;//手轮
double fish_sl=0;//手轮位移
unsigned int fish_ii=0,fish_jj=0,fish_kk=0,fish_i2=100000,fish_i4=10000,fish_da=0;//程序数 0-4294967296；ii当前索引，kk总程序段数
unsigned char fish_mz=0;//脉冲信号
unsigned char fish_fx=0,fish_aa=0,fish_bb=0,fish_cc=0,fish_jg20=0;  //脉冲方向
unsigned char fish1061=0,fish1062=0;//继电器10主轴正转；02主轴反转；00主轴停止
unsigned char fish1063=0,fish1064=0,fish1065=0,fish1066=32,fish1067=0,fish1068=0;//继电器

//////////////cad1001---cad2000  double双精度计算型
GLdouble cad1001=0.707106781,cad1002=-0.353553391,cad1003=0.612372436;//新坐标X轴向量
GLdouble cad1004=0.707106781,cad1005=0.353553391,cad1006=-0.612372436;//新坐标Y轴向量
GLdouble cad1007=0.0,cad1008=0.866025404,cad1009=0.5;//新坐标Z轴向量
GLdouble cad1019=0.0,cad1020=0.0,cad1021=1.0;//偏转角与转角,缩放
GLdouble cad1022, cad1023, cad1024;//OpenGL坐标 鼠标位置记录
GLdouble cad1025=0.0,cad1026=0.0,cad1027=0.0;//XY平面坐标  鼠标位置记录
GLdouble cad1028=0.0,cad1029=0.0,cad1030=0.0;//X,Y,Z轴缩放偏移量
GLint cad3001=0,cad3002=0,cad3003=0,cad3004=0,cad3005=0;//局部放大框线显示
//////////////cad2000---cad3000  float单精度计算型
GLfloat Tluox[16]={0.707106781,-0.353553391,0.612372436,0,0.707106781,0.353553391,-0.612372436,0,0,0.866025404,0.5,0,0,0,0,1};

class USB2//读取数据单条语句结构体		
{
public:
	double th1,th2,th3,th4,th5,th6,th7,th8;//1-8轴坐标
	double ii,jj,kk,rr,pp,qq,ll,ff,ss;//圆弧、失量、长度
	unsigned int nn;//N行号
	unsigned short sc;//注解字符串号
	unsigned char tt,hh,dd;//刀具号，补偿号，调用次数
	unsigned char g00;// "%"  "O"  "/"  ";"
	unsigned char g01;//G00,G01,G02,G03
	unsigned char g04;//G04
//	unsigned char g16;//G15,G16
	unsigned char g17;//G17,G18,G19
	unsigned char g28;//G28,G29,G30
	unsigned char g41;//G40,G41,G42
	unsigned char g43;//G43正,G44负,G490/+刀具偏置
	unsigned char g54;//G53,G54-G59
//	unsigned char g64;//G63,G64
	unsigned char g68;//G68,G69
	unsigned char g81;//G80,G81,G82,G83,G84,G85,G73,G74,G76
	unsigned char g90;//G90,G91
	unsigned char g98;//G98,G99
	unsigned char mm;//M代码
};
USB2 *fishg = (USB2 *)malloc(fish_i2*sizeof(USB2));

class USB3//数据计算用
{
public:
	double th1,th2,th3,th4,th5,th6,th7,th8;//1-8轴坐标
	double ii,jj,kk,rr,pp,qq,ll,ff,ss;//圆弧rr圆弧计算时的半径、失量、长度
	unsigned int nn;//N行号
	unsigned short sc;//注解字符串号
	unsigned char tt,hh,dd;//刀具号，补偿号，调用次数
	unsigned char g00;// "%"  "O"  "/"  ";"
	unsigned char g01;//G00,G01,G02,G03
	unsigned char g04;//G04
	unsigned char g16;//G15,G16
	unsigned char g17;//G17,G18,G19
	unsigned char g28;//G28,G29,G30
	unsigned char g41;//G40,G41,G42
	unsigned char g43;//G43,G44,G49
	unsigned char g54;//G53,G54-G59
	unsigned char g64;//G63,G64
	unsigned char g68;//G68,G69
	unsigned char g81;//G80,G81,G82,G83,G84,G85,G73,G74,G76
	unsigned char g90;//G90,G91
	unsigned char g98;//G98,G99
	unsigned char mm;//M代码

	double ti1,ti2,ti3,ti4,ti5,ti6,ti7,ti8;//1-8轴增量坐标
	double u0,v0,w0,u1,v1,w1;//矢量1
	double va,vb,vc,vd,ve;//矢量2角度2
	double h0,h1,d0,d1,l0,l1,a1;//长补，径补，长度，角度
	double cy01,cy02,cy03,cy04,cy05,cy06,cy07,cy08;//工件坐标原点
	double cy11,cy12,cy13,cy14,cy15,cy16,cy17,cy18,cy19;//工件坐标系矢量
	bool TCPM;//RTCP
};
USB3 fishm1,fishm2,fishm3,fishm4,fishm5;		//G-code calculate

class USB4//数据计算用
{
public:
	double th1,th2,th3,th4,th5,th6,th7,th8;//RTCP后1-8轴坐标
};

class USB6//显示数据
{
public:
	char  g;//速度颜色
	float x,y,z;//坐标
};
USB6 fishj[10000];		//显示数据


class USB7//轴参数结构体
{
public:
	char q1;//标记号('X','Y'...)
	bool q2;//轴类型(0:线性轴  1:旋转轴0-360)
	bool q3;//坐标轴方向控制(1:正向  0:反向)
	double q4,q5,q6;//坐标轴相对于前一轴位置
	double q7,q8,q9;//坐轴矢量
	int q10;//输出IO点                        //机床类型
	double q11;//分辩率                       //系统分辩率
	double q12;//最大移动速度                 //系统移动速度
	double q13;//加速度                       //系统加速度
	double q14;//起始速度                     //系统起始速度
	double q15;//最小位置                     //手轮加速度
	double q16;//最大位置                     //加速度角度限制
	double q17;//回退速度                     //最小圆弧加速度
	double q18;//回零速度                     //计算角度后的连接速度
	int q19;//回零方向                        //脉冲速率
	double q20;//反向间隙                     //测量距离
	double q21;//反馈分辩率
	double q22;//反馈值						//测量位置
	double q23;//跟踪误差

	double q50;//断点位置
	double q51;//机械坐标系位置(第一参考点G28、回零点)
	double q52;//(第二参考点G30、换刀点)
};
USB7 fishq[9];	//1X,2Y,3Z,4A,5B,6C,7D,8E

////////////////////////////////
POINT p,winp;
RECT winRect,glRect,m_rRect;
SYSTEMTIME sys; //系统时间

HFONT hfont1,hfont2,hfont3,hfont4;//字体
COLORREF 	RGB_bj=RGB(1,170,173),RGB_xzbj=RGB(0,200,250),RGB_zt=RGB(128,0,255),RGB_xzzt=RGB(255,0,64),RGB_ztb=RGB(255,255,255),RGB_zth=RGB(112,128,144);//背景、选中背景、字体、字体选中

int width=905, height=630, bits=16,glwidth=440,glheight=245;
HDC			glhdc=NULL;		// 窗口着色描述表句柄
HGLRC		glhRC=NULL;				// OpenGL渲染描述表句柄
HWND		hWnd=NULL,glhWnd=NULL;	// 保存我们的窗口句柄
HINSTANCE	hInstance;		// 保存程序的实例
DWORD WINAPI Fun1Proc(  LPVOID lpParameter );//线程1函数
LRESULT	CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);	// WndProc的定义
char *ProgramDraw(unsigned int pii)
{
	if(pii>=0 && pii<fish_kk)
	{
		sprintf(fish_900,"");//格式化字符串
		if(fishg[pii].nn!=-1)			sprintf(fish_900,"%sN%i ",fish_900,fishg[pii].nn);
		
		if(fishg[pii].g00==1)			sprintf(fish_900,"%s%% ",fish_900);
		else if(fishg[pii].g00==2)		sprintf(fish_900,"%sO%s ",fish_900,oeed[fishg[pii].sc]);
		else if(fishg[pii].g00==3)		sprintf(fish_900,"%s/ ",fish_900);
		else if(fishg[pii].g00==4)		sprintf(fish_900,"%s%s ",fish_900,oeed[fishg[pii].sc]);
		if(fishg[pii].g90==91)			sprintf(fish_900,"%sG91 ",fish_900);
		else if(fishg[pii].g90==90)		sprintf(fish_900,"%sG90 ",fish_900);
		if(fishg[pii].g54==53)			sprintf(fish_900,"%sG53 ",fish_900);
		else if(fishg[pii].g54==54)		sprintf(fish_900,"%sG54 ",fish_900);
		else if(fishg[pii].g54==55)		sprintf(fish_900,"%sG55 ",fish_900);
		else if(fishg[pii].g54==56)		sprintf(fish_900,"%sG56 ",fish_900);
		else if(fishg[pii].g54==57)		sprintf(fish_900,"%sG57 ",fish_900);
		else if(fishg[pii].g54==58)		sprintf(fish_900,"%sG58 ",fish_900);
		else if(fishg[pii].g54==59)		sprintf(fish_900,"%sG59 ",fish_900);
		if(fishg[pii].g98==98)			sprintf(fish_900,"%sG98 ",fish_900);
		else if(fishg[pii].g98==99)		sprintf(fish_900,"%sG99 ",fish_900);
		if(fishg[pii].g81==73)			sprintf(fish_900,"%sG73 ",fish_900);
		else if(fishg[pii].g81==74)		sprintf(fish_900,"%sG74 ",fish_900);
		else if(fishg[pii].g81==76)		sprintf(fish_900,"%sG76 ",fish_900);
		else if(fishg[pii].g81==80)		sprintf(fish_900,"%sG80 ",fish_900);
		else if(fishg[pii].g81==81)		sprintf(fish_900,"%sG81 ",fish_900);
		else if(fishg[pii].g81==82)		sprintf(fish_900,"%sG82 ",fish_900);
		else if(fishg[pii].g81==83)		sprintf(fish_900,"%sG83 ",fish_900);
		else if(fishg[pii].g81==84)		sprintf(fish_900,"%sG84 ",fish_900);
		else if(fishg[pii].g81==85)		sprintf(fish_900,"%sG85 ",fish_900);
		if(fishg[pii].g28==28)			sprintf(fish_900,"%sG28 ",fish_900);
		else if(fishg[pii].g28==29)		sprintf(fish_900,"%sG29 ",fish_900);
		else if(fishg[pii].g28==30)		sprintf(fish_900,"%sG30 ",fish_900);
		if(fishg[pii].g43==43)			sprintf(fish_900,"%sG43 ",fish_900);
		else if(fishg[pii].g43==143)	sprintf(fish_900,"%sG43.4 ",fish_900);
		else if(fishg[pii].g43==44)		sprintf(fish_900,"%sG44 ",fish_900);
		else if(fishg[pii].g43==49)		sprintf(fish_900,"%sG49 ",fish_900);
		if(fishg[pii].g41==40)			sprintf(fish_900,"%sG40 ",fish_900);
		else if(fishg[pii].g41==41)		sprintf(fish_900,"%sG41 ",fish_900);
		else if(fishg[pii].g41==42)		sprintf(fish_900,"%sG42 ",fish_900);
		if(fishg[pii].g68==68)			sprintf(fish_900,"%sG68 ",fish_900);
		else if(fishg[pii].g68==168)	sprintf(fish_900,"%sG68.2 ",fish_900);
		else if(fishg[pii].g68==69)		sprintf(fish_900,"%sG69 ",fish_900);
		if(fishg[pii].g17==17)			sprintf(fish_900,"%sG17 ",fish_900);
		else if(fishg[pii].g17==18)		sprintf(fish_900,"%sG18 ",fish_900);
		else if(fishg[pii].g17==19)		sprintf(fish_900,"%sG19 ",fish_900);
		if(fishg[pii].g01==0)			sprintf(fish_900,"%sG0 ",fish_900);
		else if(fishg[pii].g01==1)		sprintf(fish_900,"%sG1 ",fish_900);
		else if(fishg[pii].g01==2)		sprintf(fish_900,"%sG2 ",fish_900);
		else if(fishg[pii].g01==3)		sprintf(fish_900,"%sG3 ",fish_900);
		if(fishg[pii].g04==4)			sprintf(fish_900,"%sG4 ",fish_900);
		
		if(fishg[pii].th1!=0.00000012)			sprintf(fish_900,"%s%c%g ",fish_900,fishq[1].q1,fishg[pii].th1);
		if(fishg[pii].th2!=0.00000012)			sprintf(fish_900,"%s%c%g ",fish_900,fishq[2].q1,fishg[pii].th2);
		if(fishg[pii].th3!=0.00000012)			sprintf(fish_900,"%s%c%g ",fish_900,fishq[3].q1,fishg[pii].th3);
		if(fishg[pii].ii!=0.00000012)			sprintf(fish_900,"%sI%g ",fish_900,fishg[pii].ii);
		if(fishg[pii].jj!=0.00000012)			sprintf(fish_900,"%sJ%g ",fish_900,fishg[pii].jj);
		if(fishg[pii].kk!=0.00000012)			sprintf(fish_900,"%sK%g ",fish_900,fishg[pii].kk);
		if(fishg[pii].th4!=0.00000012)			sprintf(fish_900,"%s%c%g ",fish_900,fishq[4].q1,fishg[pii].th4);
		if(fishg[pii].th5!=0.00000012)			sprintf(fish_900,"%s%c%g ",fish_900,fishq[5].q1,fishg[pii].th5);
		if(fishg[pii].th6!=0.00000012)			sprintf(fish_900,"%s%c%g ",fish_900,fishq[6].q1,fishg[pii].th6);
		if(fishg[pii].th7!=0.00000012)			sprintf(fish_900,"%s%c%g ",fish_900,fishq[7].q1,fishg[pii].th7);
		if(fishg[pii].th8!=0.00000012)			sprintf(fish_900,"%s%c%g ",fish_900,fishq[8].q1,fishg[pii].th8);
		if(fishg[pii].rr!=0.00000012)			sprintf(fish_900,"%sR%g ",fish_900,fishg[pii].rr);
		if(fishg[pii].pp!=0.00000012)			sprintf(fish_900,"%sP%g ",fish_900,fishg[pii].pp);
		if(fishg[pii].qq!=0.00000012)			sprintf(fish_900,"%sQ%g ",fish_900,fishg[pii].qq);
		if(fishg[pii].ll!=0.00000012)			sprintf(fish_900,"%sL%g ",fish_900,fishg[pii].ll);
		if(fishg[pii].tt!=255)					sprintf(fish_900,"%sT%i ",fish_900,fishg[pii].tt);
		if(fishg[pii].hh!=255)					sprintf(fish_900,"%sH%i ",fish_900,fishg[pii].hh);
		if(fishg[pii].dd!=255)					sprintf(fish_900,"%sD%i ",fish_900,fishg[pii].dd);
		if(fishg[pii].mm!=255)					sprintf(fish_900,"%sM%i ",fish_900,fishg[pii].mm);
		if(fishg[pii].ff!=0.00000012)			sprintf(fish_900,"%sF%g ",fish_900,fishg[pii].ff);
		if(fishg[pii].ss!=0.00000012)			sprintf(fish_900,"%sS%g ",fish_900,fishg[pii].ss);
		sprintf(fish_900,"%s\n",fish_900);
		int n=0;
		while(fish_900[n]!='\n')
			n++;
		fish_900[n-1]='\n';
		fish_900[n]='\0';
	}
	else  sprintf(fish_900,"\n");
	return fish_900;
}


bool DrawGLScene(GLvoid)							// 此过程中包括所有的绘制代码
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);		// 清除屏幕及深度缓存
	glLoadIdentity();						// 重置模型观察矩阵
	glTranslatef(0.0f,0.0f,99999990.0f);//将字体抬高
	////////////////////////////////////统计区显示
	glColor3f(1.0f,0.0f,0.5f);//画主窗口线
	glBegin(GL_LINE_LOOP);
	glVertex2f(-glwidth/2+1,glheight/2-1);
	glVertex2f(glwidth/2-1,glheight/2-1);
	glVertex2f(glwidth/2-1,-glheight/2+1);
	glVertex2f(-glwidth/2+1,-glheight/2+1);
	glEnd();

	if(cad3005==9011)
	{
		glColor3f(1.0f,0.0f,1.0);//紫色
		glBegin(GL_LINE_LOOP);
		glVertex3f(cad3001-199,151-cad3002,0);
		glVertex3f(cad3003-199,151-cad3002,0);
		glVertex3f(cad3003-199,151-cad3004,0);
		glVertex3f(cad3001-199,151-cad3004,0);
		glEnd();	
	}

	glTranslatef(0.0f,0.0f,-99999990.0f);//将字体复位
	glMultMatrixf(Tluox);							// 应用我们的变换矩阵
	glScalef (GLfloat(cad1021),GLfloat(cad1021),GLfloat(cad1021));//比例缩放
	glTranslatef(GLfloat(cad1028),GLfloat(cad1029),GLfloat(cad1030));		//平移
	glPushMatrix();									//保存当前的矩阵
	glBegin(GL_LINES) ;
	glColor3f(1.0f,0.0f,0.0f);			// 颜色改成红色
	glVertex3f(0.0, 0.0, 0.0);
	glVertex3f(GLfloat(50.0/cad1021), 0.0, 0.0);
	glColor3f(0.0f,1.0f,0.0f);			// 颜色改为绿色
	glVertex3f(0.0, 0.0, 0.0);
	glVertex3f(0.0, GLfloat(50.0/cad1021), 0.0);
	glColor3f(0.0f,0.0f,1.0f);			// 颜色改成蓝色
	glVertex3f(0.0, 0.0, 0.0);
	glVertex3f(0.0, 0.0, GLfloat(50.0/cad1021));
	glEnd();

	glBegin(GL_LINE_STRIP);
	for(int m=0;m<fish_i4;m++)//显示路径
	{
		int n=fish_jj-m-1;
		if(n<0)		n=n+10000;
		if(fishj[n].g==0 )	glColor3f(1.0f,0.0f,0.0f);			// 颜色改成红色
		else 				glColor3f(0.0f,1.0f,0.0f);			// 颜色改成绿色
		glVertex3f(fishj[n].x,fishj[n].y,fishj[n].z);
	}
	glEnd();
	glColor3f(1.0f,0.0f,1.0);//紫色
	glBegin(GL_POINTS);//画点
	glVertex3f(fishq[1].q50,fishq[2].q50,fishq[3].q50);
	glEnd();
	glPopMatrix(); // 弹出保存的矩阵
	return TRUE;										//  一切 OK
}


void DrawAPIScene()							// 此过程中包括所有的绘制代码
{
	if(fish1050==0 && fish_errer==0)
	{
		if(fish_o1>0 && fish1052==FALSE)
			SendMessage(hWnd,WM_COMMAND,905,TRUE);//发送循环启动消息
		if(fish1016>12 && recbuf[16]==1)
		{
			fish1016=0;
			if(fish_o2<=1 )//自动方式
			{
				fish_o1=1;
				SendMessage(hWnd,WM_COMMAND,905,TRUE);//发送循环启动消息
			}else if(fish_o1<fish_o2)//自动方式
				fish_o1++;
		}
	}
	fish1016++;
	GetCursorPos(&p);//获得屏幕坐标
	HDC winhdc=GetDC(hWnd);//获取着色例表
	HPEN winhP=CreatePen(PS_SOLID,2,RGB(255,0,122));//创建画笔

	HDC MemDC =CreateCompatibleDC(winhdc);//创建与指定设备兼容的内存设备上下文环境
//	HBITMAP BmpMem=CreateCompatibleBitmap(winhdc,width,height);//创建黑色位图
//	HBITMAP BmpMem=(HBITMAP)LoadBitmap(hInstance, MAKEINTRESOURCE(IDB_BITMAP1));//从资源中载入位图
	HBITMAP BmpMem=(HBITMAP)LoadImage(hInstance,f_nbmp,IMAGE_BITMAP,0,0,LR_LOADFROMFILE | LR_CREATEDIBSECTION);//载入位图
	SelectObject(MemDC, BmpMem); //将位图选择进内存DC(背景)
	SelectObject(MemDC,winhP);//使用画笔
	SelectObject(MemDC,hfont1);//使用字体
	SetBkMode(MemDC, TRANSPARENT);//取消选中背景色
	
	GetWindowRect(GetDlgItem(hWnd,901),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1050==0)	SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_ztb); //设置字体颜色
	DrawText(MemDC,"自  动",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	GetWindowRect(GetDlgItem(hWnd,902),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1050==1)	SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_ztb); //设置字体颜色
	DrawText(MemDC,"手  动",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	GetWindowRect(GetDlgItem(hWnd,903),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1050==2)	SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_ztb); //设置字体颜色
	DrawText(MemDC,"手  轮",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	GetWindowRect(GetDlgItem(hWnd,904),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1050==8)	SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_ztb); //设置字体颜色
	DrawText(MemDC,"回  零",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	GetWindowRect(GetDlgItem(hWnd,905),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1053)	SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_ztb); //设置字体颜色
	DrawText(MemDC,"循环开始",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	GetWindowRect(GetDlgItem(hWnd,906),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else if(!fish1053)	SetTextColor(MemDC, RGB_zth); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_ztb); //设置字体颜色
	DrawText(MemDC,"复  位",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	GetWindowRect(GetDlgItem(hWnd,1000),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1052)	SetTextColor(MemDC, RGB(171,168,153)); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,"加载程序",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	GetWindowRect(GetDlgItem(hWnd,1001),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1052)	SetTextColor(MemDC, RGB(171,168,153)); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,"参数设置",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	GetWindowRect(GetDlgItem(hWnd,1002),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1052)	SetTextColor(MemDC, RGB(171,168,153)); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,"坐标系",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	GetWindowRect(GetDlgItem(hWnd,1003),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1052)	SetTextColor(MemDC, RGB(171,168,153)); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,"刀具参数",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	GetWindowRect(GetDlgItem(hWnd,1004),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1052)	SetTextColor(MemDC, RGB(171,168,153)); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,"测量刀长",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
    GetWindowRect(GetDlgItem(hWnd,1005),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1052)	SetTextColor(MemDC, RGB(171,168,153)); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,"模拟演示",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	GetWindowRect(GetDlgItem(hWnd,1006),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1052)	SetTextColor(MemDC, RGB(171,168,153)); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,"保存程序",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
/*	GetWindowRect(GetDlgItem(hWnd,1007),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,"碰撞检测",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);*/
	
/*	GetWindowRect(GetDlgItem(hWnd,1008),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1058)	SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_zt); //设置字体颜色
	DrawText(MemDC,"单段执行",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	GetWindowRect(GetDlgItem(hWnd,1009),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1059)	SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_zt); //设置字体颜色
	DrawText(MemDC,"跳跃",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	GetWindowRect(GetDlgItem(hWnd,1010),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1057)	SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_zt); //设置字体颜色
	DrawText(MemDC,"选停",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);*/
	
	GetWindowRect(GetDlgItem(hWnd,1011),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1061)	SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_ztb); //设置字体颜色
	DrawText(MemDC,"正转",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	GetWindowRect(GetDlgItem(hWnd,1012),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1062)	SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_ztb); //设置字体颜色
	DrawText(MemDC,"反转",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	GetWindowRect(GetDlgItem(hWnd,1013),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1063)	SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_ztb); //设置字体颜色
	DrawText(MemDC,"水冷",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	GetWindowRect(GetDlgItem(hWnd,1014),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1064)	SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_ztb); //设置字体颜色
	DrawText(MemDC,"雾冷",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	GetWindowRect(GetDlgItem(hWnd,1015),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1065)	SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_ztb); //设置字体颜色
	DrawText(MemDC,"O5",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	GetWindowRect(GetDlgItem(hWnd,1016),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1066)	SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_ztb); //设置字体颜色
	DrawText(MemDC,"O6",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	GetWindowRect(GetDlgItem(hWnd,1017),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1067)	SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_ztb); //设置字体颜色
	DrawText(MemDC,"O7",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	GetWindowRect(GetDlgItem(hWnd,1018),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else if(fish1068)	SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_ztb); //设置字体颜色
	DrawText(MemDC,"O8",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	GetWindowRect(GetDlgItem(hWnd,1019),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,"技术支持",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	//////显示程序
	SelectObject(MemDC,hfont3);//使用字体
	SetBkMode(MemDC, TRANSPARENT);//取消选中背景色
	SetTextColor(MemDC, RGB_zt); //设置字体颜色
	
	GetClientRect(GetDlgItem(hWnd,1099),&glRect);//获取控件位置
	iDraw1=DrawText(MemDC,ProgramDraw(fish_ii-1),strlen(ProgramDraw(fish_ii-1)),&glRect,DT_EDITCONTROL|DT_WORDBREAK);
	glRect.top=glRect.top+iDraw1;
	SetBkMode(MemDC, OPAQUE);
	SetBkColor(MemDC, RGB_xzbj); //设置选中颜色
	SetTextColor(MemDC, RGB_zth); //设置字体颜色
	iDraw2=DrawText(MemDC,ProgramDraw(fish_ii),strlen(ProgramDraw(fish_ii)),&glRect,DT_EDITCONTROL|DT_WORDBREAK);
	glRect.top=glRect.top+iDraw2;
	SetBkMode(MemDC, TRANSPARENT);//取消选中背景色
	SetTextColor(MemDC, RGB_zth); //设置字体颜色
	iDraw3=DrawText(MemDC,ProgramDraw(fish_ii+1),strlen(ProgramDraw(fish_ii+1)),&glRect,DT_EDITCONTROL|DT_WORDBREAK);
	glRect.top=glRect.top+iDraw3;
	iDraw4=DrawText(MemDC,ProgramDraw(fish_ii+2),strlen(ProgramDraw(fish_ii+2)),&glRect,DT_EDITCONTROL|DT_WORDBREAK);
	glRect.top=glRect.top+iDraw4;
	iDraw5=DrawText(MemDC,ProgramDraw(fish_ii+3),strlen(ProgramDraw(fish_ii+3)),&glRect,DT_EDITCONTROL|DT_WORDBREAK);
	glRect.top=glRect.top+iDraw5;
	iDraw6=DrawText(MemDC,ProgramDraw(fish_ii+4),strlen(ProgramDraw(fish_ii+4)),&glRect,DT_EDITCONTROL|DT_WORDBREAK);
	glRect.top=glRect.top+iDraw6;
	iDraw7=DrawText(MemDC,ProgramDraw(fish_ii+5),strlen(ProgramDraw(fish_ii+5)),&glRect,DT_EDITCONTROL|DT_WORDBREAK);
	glRect.top=glRect.top+iDraw7;
	iDraw8=DrawText(MemDC,ProgramDraw(fish_ii+6),strlen(ProgramDraw(fish_ii+6)),&glRect,DT_EDITCONTROL|DT_WORDBREAK);
	glRect.top=glRect.top+iDraw8;
	iDraw9=DrawText(MemDC,ProgramDraw(fish_ii+7),strlen(ProgramDraw(fish_ii+7)),&glRect,DT_EDITCONTROL|DT_WORDBREAK);
	glRect.top=glRect.top+iDraw9;
	DrawText(MemDC,ProgramDraw(fish_ii+8),strlen(ProgramDraw(fish_ii+8)),&glRect,DT_EDITCONTROL|DT_WORDBREAK);
	/////////////////////////显示坐标值
	SelectObject(MemDC,hfont2);//使用字体

	GetWindowRect(GetDlgItem(hWnd,1020),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,"机械坐标",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);

	GetWindowRect(GetDlgItem(hWnd,1030),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_zth); //设置字体颜色
	sprintf(Name_Draw0,"工件坐标",fishm2.g54);
	DrawText(MemDC,Name_Draw0,-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);

	GetWindowRect(GetDlgItem(hWnd,1040),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,"相对坐标",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);

	GetWindowRect(GetDlgItem(hWnd,1050),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,"剩余进给",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);

	GetWindowRect(GetDlgItem(hWnd,1060),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_zth); //设置字体颜色
	if(fishm2.TCPM)
		DrawText(MemDC,"RCTP-ON",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	else
		DrawText(MemDC,"RTCP-OFF",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);

	
/*	GetWindowRect(GetDlgItem(hWnd,1093),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,"显 长",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);*/

	GetWindowRect(GetDlgItem(hWnd,1094),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,"清 屏",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);

	GetWindowRect(GetDlgItem(hWnd,1095),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,"三 维",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);

	GetWindowRect(GetDlgItem(hWnd,1096),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else 	SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,"俯 视",-1,&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);

	SetBkMode(MemDC, TRANSPARENT);//取消选中背景色

	sprintf(Name_Draw0,"  %.3f",int(fishm2.th1*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1021),&m_rRect);//获得窗口位置
	
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	sprintf(Name_Draw0,"  %.3f",int(fishm2.th2*1000.0+0.5)/1000.0);
	
	GetWindowRect(GetDlgItem(hWnd,1022),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int(fishm2.th3*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1023),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f", int(fishm2.th4*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1024),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int(fishm2.th5*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1025),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int(fishm2.th6*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1026),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int(fishm2.th7*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1027),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);

	sprintf(Name_Draw0,"  %.3f",int(fishm2.th8*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1028),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int((fishm2.th1-fishm2.cy01)*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1031),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int((fishm2.th2-fishm2.cy02)*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1032),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int((fishm2.th3-fishm2.cy03)*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1033),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int((fishm2.th4-fishm2.cy04)*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1034),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int((fishm2.th5-fishm2.cy05)*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1035),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int((fishm2.th6-fishm2.cy06)*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1036),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int((fishm2.th7-fishm2.cy07)*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1037),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int((fishm2.th8-fishm2.cy08)*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1038),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	


	sprintf(Name_Draw0,"  %.3f",int((fishm2.th1-fish_x10)*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1041),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int((fishm2.th2-fish_y10)*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1042),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int((fishm2.th3-fish_z10)*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1043),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int((fishm2.th4-fish_a10)*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1044),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int((fishm2.th5-fish_b10)*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1045),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);

	sprintf(Name_Draw0,"  %.3f",int((fishm2.th6-fish_c10)*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1046),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int((fishm2.th7-fish_d10)*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1047),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int((fishm2.th8-fish_e10)*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1048),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	if(fish1055)		sprintf(Name_Draw0,"  %.3f",int((fishm1.th1+fishm2.ti1-fishm2.th1)*1000.0+0.5)/1000.0);
	else				sprintf(Name_Draw0,"  0.000",fishq[1].q1);
	GetWindowRect(GetDlgItem(hWnd,1051),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	
	if(fish1055)		sprintf(Name_Draw0,"  %.3f",int((fishm1.th2+fishm2.ti2-fishm2.th2)*1000.0+0.5)/1000.0);
	else				sprintf(Name_Draw0,"  0.000",fishq[2].q1);
	GetWindowRect(GetDlgItem(hWnd,1052),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	if(fish1055)	sprintf(Name_Draw0,"  %.3f",int((fishm1.th3+fishm2.ti3-fishm2.th3)*1000.0+0.5)/1000.0);	
	else			sprintf(Name_Draw0,"  0.000",fishq[3].q1);	
	GetWindowRect(GetDlgItem(hWnd,1053),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	if(fish1055)		sprintf(Name_Draw0,"  %.3f",int((fishm1.th4+fishm2.ti4-fishm2.th4)*1000.0+0.5)/1000.0);
	else				sprintf(Name_Draw0,"  0.000",fishq[4].q1);
	GetWindowRect(GetDlgItem(hWnd,1054),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	if(fish1055)		sprintf(Name_Draw0,"  %.3f",int((fishm1.th5+fishm2.ti5-fishm2.th5)*1000.0+0.5)/1000.0);
	else				sprintf(Name_Draw0,"  0.000",fishq[5].q1);
	GetWindowRect(GetDlgItem(hWnd,1055),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	if(fish1055)		sprintf(Name_Draw0,"  %.3f",int((fishm1.th6+fishm2.ti6-fishm2.th6)*1000.0+0.5)/1000.0);
	else				sprintf(Name_Draw0,"  0.000",fishq[6].q1);
	GetWindowRect(GetDlgItem(hWnd,1056),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	if(fish1055)		sprintf(Name_Draw0,"  %.3f",int((fishm1.th7+fishm2.ti7-fishm2.th7)*1000.0+0.5)/1000.0);
	else				sprintf(Name_Draw0,"  0.000",fishq[7].q1);
	GetWindowRect(GetDlgItem(hWnd,1057),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	if(fish1055)		sprintf(Name_Draw0,"  %.3f",int((fishm1.th8+fishm2.ti8-fishm2.th8)*1000.0+0.5)/1000.0);
	else				sprintf(Name_Draw0,"  0.000",fishq[8].q1);
	GetWindowRect(GetDlgItem(hWnd,1058),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int(fishq[1].q50*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1061),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(fish1050==2 && recbuf[20]==1)//手轮时接收数据					
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int(fishq[2].q50*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1062),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(fish1050==2 && recbuf[20]==2)//手轮时接收数据					
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int(fishq[3].q50*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1063),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(fish1050==2 && recbuf[20]==3)//手轮时接收数据					
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int(fishq[4].q50*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1064),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(fish1050==2 && recbuf[20]==4)//手轮时接收数据					
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int(fishq[5].q50*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1065),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(fish1050==2 && recbuf[20]==5)//手轮时接收数据					
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int(fishq[6].q50*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1066),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(fish1050==2 && recbuf[20]==6)//手轮时接收数据					
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int(fishq[7].q50*1000.0+0.5)/1000.0);
	GetWindowRect(GetDlgItem(hWnd,1067),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(fish1050==2 && recbuf[20]==7)//手轮时接收数据					
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  %.3f",int(fishq[8].q50*1000.0+0.5)/1000.0);

	GetWindowRect(GetDlgItem(hWnd,1068),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(fish1050==2 && recbuf[20]==8)//手轮时接收数据					
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	/////////////////////////
	SetBkMode(MemDC, TRANSPARENT);//取消选中背景色
	SetTextColor(MemDC, RGB_zth); //设置字体颜色
	sprintf(Name_Draw0,"程序状态:%d/%d\nG%.2d G%.2d G%.2d G%.2d G%.2d G%.2d G%.2d G%.2d G%.2d T%.2d H%.2d D%.2d S%d F%d",
		fish_o1,fish_o2,fishm2.g01,fishm2.g17,fishm2.g41,fishm2.g43,fishm2.g54+53,fishm2.g68,fishm2.g81,fishm2.g90,fishm2.g98,fishm2.tt,fishm2.hh,fishm2.dd,int(fishm2.ss*fish_zzbl+0.5),int(fish_feed+0.5));
	
	GetWindowRect(GetDlgItem(hWnd,1092),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_EDITCONTROL|DT_WORDBREAK);

	SelectObject(MemDC,hfont3);//使用字体
	sprintf(Name_Draw0,"已执行段:%d",fish_ii);	
	GetWindowRect(GetDlgItem(hWnd,1080),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB(255,255,0)); //设置字体颜色

	GetWindowRect(GetDlgItem(hWnd,1088),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,"进给倍率",strlen("进给倍率"),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);

	GetWindowRect(GetDlgItem(hWnd,1089),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,"主轴倍率",strlen("主轴倍率"),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);


	SetTextColor(MemDC, RGB_zth); //设置字体颜色

	GetWindowRect(GetDlgItem(hWnd,1086),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,winRect.top=glRect.top=winp.y;
	winRect.left=glRect.right=glRect.left+int(fish_jgbl*150);
	winRect.bottom=glRect.bottom=glRect.top+12;
	winRect.right=winRect.left+100;
	MoveToEx(MemDC,glRect.left,glRect.top,NULL);
	LineTo(MemDC,glRect.right,glRect.top);
	LineTo(MemDC,glRect.right,glRect.bottom);
	LineTo(MemDC,glRect.left,glRect.bottom);
	LineTo(MemDC,glRect.left,glRect.top);
	sprintf(Name_Draw0," %.1f%%",fish_jgbl*100);
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&winRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	GetWindowRect(GetDlgItem(hWnd,1087),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,winRect.top=glRect.top=winp.y;
	winRect.left=glRect.right=glRect.left+int(fish_zzbl*150);
	winRect.bottom=glRect.bottom=glRect.top+12;
	winRect.right=winRect.left+100;
	MoveToEx(MemDC,glRect.left,glRect.top,NULL);
	LineTo(MemDC,glRect.right,glRect.top);
	LineTo(MemDC,glRect.right,glRect.bottom);
	LineTo(MemDC,glRect.left,glRect.bottom);
	LineTo(MemDC,glRect.left,glRect.top);
	sprintf(Name_Draw0," %.1f%%",fish_zzbl*100);
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&winRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);

	sprintf(Name_Draw0,"已执行段:%d",fish_ii);
	GetWindowRect(GetDlgItem(hWnd,1080),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC, RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	

	sprintf(Name_Draw0,"总程序段:%d",fish_kk);
	GetWindowRect(GetDlgItem(hWnd,1081),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	if(PtInRect(&m_rRect,p))//判断鼠标是否在控件内
		SetTextColor(MemDC, RGB_xzzt); //设置字体颜色
	else
		SetTextColor(MemDC,RGB_zth); //设置字体颜色
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);

	GetLocalTime( &sys ); //获取系统时间
	if(fish1052)
		fish_time2=sys.wDay*86400.0+sys.wHour*3600.0+sys.wMinute*60.0+sys.wSecond;
	SetTextColor(MemDC, RGB_zth); //设置字体颜色
	sprintf(Name_Draw0,"已加工时间:%.2d:%.2d:%.2d",int((fish_time2-fish_time1)/3600),int((fish_time2-fish_time1)/60-int((fish_time2-fish_time1)/3600)*60),int((fish_time2-fish_time1)-int((fish_time2-fish_time1)/60)*60));
	GetWindowRect(GetDlgItem(hWnd,1082),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"预计需时间: %.3d:%.2d",int(((fish_time2-fish_time1)/fish_ii*fish_kk-(fish_time2-fish_time1))/60),int(((fish_time2-fish_time1)/fish_ii*fish_kk-(fish_time2-fish_time1))-int(((fish_time2-fish_time1)/fish_ii*fish_kk-(fish_time2-fish_time1))/60)*60));
	GetWindowRect(GetDlgItem(hWnd,1083),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"%4d-%02d-%02d",sys.wYear,sys.wMonth,sys.wDay);
	GetWindowRect(GetDlgItem(hWnd,1084),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	
	sprintf(Name_Draw0,"%02d:%02d:%02d",sys.wHour,sys.wMinute,sys.wSecond);

	GetWindowRect(GetDlgItem(hWnd,1085),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_CENTER|DT_VCENTER|DT_END_ELLIPSIS);
	
	sprintf(Name_Draw0,"  IO输入\n  %.2d %.2d %.2d %.2d\n  %.2d %.2d %.2d %.2d\n  %.2d %.2d %.2d %.2d\n  %.2d %.2d %.2d %.2d\n  %.2d %.2d %.2d %.2d"
		,recbuf[1],recbuf[2],recbuf[3],recbuf[4]
		,recbuf[5],recbuf[6],recbuf[7],recbuf[8]
		,recbuf[9],recbuf[10],recbuf[11],recbuf[12]
		,recbuf[13],recbuf[14],recbuf[15],recbuf[16]
		,recbuf[17],recbuf[18],recbuf[19],recbuf[20]);


	GetWindowRect(GetDlgItem(hWnd,1090),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_EDITCONTROL|DT_WORDBREAK);



	if(fish_errer!=0)////报警输出////
	{
		if(fish_errer==1001)
			sprintf(Name_Draw0,"系统报警: USB发送数据失败!");
		else if(fish_errer==1002)
			sprintf(Name_Draw0,"系统报警: USB读取数据失败!");
		else if(fish_errer==1003)
			sprintf(Name_Draw0,"系统报警: 请加载程序!");
		else if(fish_errer==1004)
			sprintf(Name_Draw0,"系统报警: 请选择自动加工状态!");
		else if(fish_errer==1005)
			sprintf(Name_Draw0,"系统报警: 硬超程!");
		else if(fish_errer==1006)
			sprintf(Name_Draw0,"系统报警: 伺服驱动报警!");
		else if(fish_errer==100)
			sprintf(Name_Draw0,"系统报警: 第1轴 '-' 方向超程!");
		else if(fish_errer==101)
			sprintf(Name_Draw0,"系统报警: 第1轴 '+' 方向超程!");
		else if(fish_errer==102)
			sprintf(Name_Draw0,"系统报警: 第2轴 '-' 方向超程!");
		else if(fish_errer==103)
			sprintf(Name_Draw0,"系统报警: 第2轴 '+' 方向超程!");
		else if(fish_errer==104)
			sprintf(Name_Draw0,"系统报警: 第3轴 '-' 方向超程!");
		else if(fish_errer==105)
			sprintf(Name_Draw0,"系统报警: 第3轴 '+' 方向超程!");
		else if(fish_errer==106)
			sprintf(Name_Draw0,"系统报警: 第4轴 '-' 方向超程!");
		else if(fish_errer==107)
			sprintf(Name_Draw0,"系统报警: 第4轴 '+' 方向超程!");
		else if(fish_errer==108)
			sprintf(Name_Draw0,"系统报警: 第5轴 '-' 方向超程!");
		else if(fish_errer==109)
			sprintf(Name_Draw0,"系统报警: 第5轴 '+' 方向超程!");
		else if(fish_errer==110)
			sprintf(Name_Draw0,"系统报警: 第6轴 '-' 方向超程!");
		else if(fish_errer==111)
			sprintf(Name_Draw0,"系统报警: 第6轴 '+' 方向超程!");
		else if(fish_errer==112)
			sprintf(Name_Draw0,"系统报警: 第7轴 '-' 方向超程!");
		else if(fish_errer==113)
			sprintf(Name_Draw0,"系统报警: 第7轴 '+' 方向超程!");
		else if(fish_errer==114)
			sprintf(Name_Draw0,"系统报警: 第8轴 '-' 方向超程!");
		else if(fish_errer==115)
			sprintf(Name_Draw0,"系统报警: 第8轴 '+' 方向超程!");
		else if(fish_errer==117)
			sprintf(Name_Draw0,"系统报警: 工业机械手关节无法解算!");
		else if(fish_errer==121)
			sprintf(Name_Draw0,"系统报警: 关节无法解算!");
		else if(fish_errer==1007)
			sprintf(Name_Draw0,"系统报警: G28或G30指令格式错误!");
		else if(fish_errer==1008)
			sprintf(Name_Draw0,"系统报警: 圆弧半径数据不相等!");
		else if(fish_errer==1009)
			sprintf(Name_Draw0,"系统报警: 圆弧格式错误或用R编程不能用于整圆!");
		else if(fish_errer==1010)
			sprintf(Name_Draw0,"系统报警: 用R编程不能用于整圆或圆弧格式错误!");
		else if(fish_errer==1011)
			sprintf(Name_Draw0,"系统报警: 7776类型必须在零点位置时才可启动RTCP!");
		else if(fish_errer==9999)
			sprintf(Name_Draw0,"系统报警: 程序复位，请再按一次复位按扭!");
		else 
			sprintf(Name_Draw0,"系统报警: %d/未知系统性错误!",fish_errer);//坐标轴超程序报警
	}
	else sprintf(Name_Draw0,"系统报警: 运行正常!");



	GetWindowRect(GetDlgItem(hWnd,1091),&m_rRect);//获得窗口位置
	winp.x=m_rRect.left,winp.y=m_rRect.top;
	ScreenToClient(hWnd,&winp);
	glRect.left=winp.x,glRect.top=winp.y;
	winp.x=m_rRect.right,winp.y=m_rRect.bottom;
	ScreenToClient(hWnd,&winp);
	glRect.right=winp.x,glRect.bottom=winp.y;
	DrawText(MemDC,Name_Draw0,strlen(Name_Draw0),&glRect,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);

	BitBlt(MemDC, 455, 5, glwidth, glheight, glhdc, 0, 0, SRCCOPY);
	BitBlt(winhdc, 0, 0, width, height, MemDC, 0, 0, SRCCOPY); //再将内存缓冲区中的数据绘制到屏幕上.
	DeleteObject(winhP);//删除画笔
	DeleteObject(BmpMem);
	DeleteDC(MemDC);
	DeleteDC(winhdc);
}