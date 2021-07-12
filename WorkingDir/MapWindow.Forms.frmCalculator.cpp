//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "MapWindow.Forms.frmCalculator.h"

namespace MapWindow
{
	namespace Forms
	{

		void frmCalculator::Dispose(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void frmCalculator::InitializeComponent()
		{
			this->lblFieldTitle = new System::Windows::Forms::Label();
			this->lstViewFields = new System::Windows::Forms::ListView();
			this->lstBoxFunctions = new System::Windows::Forms::ListBox();
			this->lblFunctions = new System::Windows::Forms::Label();
			this->btnClaculate = new System::Windows::Forms::Button();
			this->btnClose = new System::Windows::Forms::Button();
			this->btnPlus = new System::Windows::Forms::Button();
			this->btnDivide = new System::Windows::Forms::Button();
			this->btnMultiply = new System::Windows::Forms::Button();
			this->btnMinus = new System::Windows::Forms::Button();
			this->lblDestinationFieldTitle = new System::Windows::Forms::Label();
			this->comDestFieldComboBox = new System::Windows::Forms::ComboBox();
			this->lblAssignment = new System::Windows::Forms::Label();
			this->rtxtComputaion = new System::Windows::Forms::RichTextBox();
			this->linkLabel1 = new System::Windows::Forms::LinkLabel();
			this->lblComputaion = new System::Windows::Forms::Label();
			this->SuspendLayout();
			// 
			// lblFieldTitle
			// 
			this->lblFieldTitle->AutoSize = true;
			this->lblFieldTitle->Location = new System::Drawing::Point(15, 12);
			this->lblFieldTitle->Name = L"lblFieldTitle";
			this->lblFieldTitle->Size = new System::Drawing::Size(129, 13);
			this->lblFieldTitle->TabIndex = 0;
			this->lblFieldTitle->Text = L"Table Fields: Double click";
			// 
			// lstViewFields
			// 
			this->lstViewFields->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 9.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(0)));
			this->lstViewFields->FullRowSelect = true;
			this->lstViewFields->Location = new System::Drawing::Point(18, 35);
			this->lstViewFields->Name = L"lstViewFields";
			this->lstViewFields->ShowItemToolTips = true;
			this->lstViewFields->Size = new System::Drawing::Size(247, 149);
			this->lstViewFields->TabIndex = 1;
			this->lstViewFields->TileSize = new System::Drawing::Size(247, 30);
			this->lstViewFields->UseCompatibleStateImageBehavior = false;
			this->lstViewFields->View = System::Windows::Forms::View::SmallIcon;
			this->lstViewFields->SelectedIndexChanged += new System::EventHandler(this->lstViewFields_SelectedIndexChanged);
			this->lstViewFields->DoubleClick += new System::EventHandler(this->lstViewFields_DoubleClick);
			// 
			// lstBoxFunctions
			// 
			this->lstBoxFunctions->FormattingEnabled = true;
			this->lstBoxFunctions->Items->AddRange({L"+", L"-", L"*", L"/", L"%", L"\\", L"^", L"!", L"abs(x)", L"atan(x)", L"cos(x)", L"sin(x)", L"exp(x)", L"fix(x)", L"int(x)", L"dec(x)", L"ln(x)", L"log(x)", L"logN(x,n)", L"rnd(x)", L"sgn(x)", L"sqr(x)", L"cbr(x)", L"tan(x)", L"acos(x)", L"asin(x)", L"cosh(x)", L"sinh(x)", L"tanh(x)", L"acosh(x)", L"asinh(x)", L"atanh(x)", L"root(x,n)", L"mod(a,b)", L"fact(x)", L"comb(n,k)", L"perm(n,k)", L"min(a,b)", L"max(a,b)", L"mcd(a,b)", L"mcm(a,b)", L"gcd(a,b)", L"lcm(a,b)", L"csc(x)", L"sec(x)", L"cot(x)", L"acsc(x)", L"asec(x)", L"acot(x)", L"csch(x)", L"sech(x)", L"coth(x)", L"acsch(x)", L"asech(x)", L"acoth(x)", L"rad(x)", L"deg(x)", L"grad(x)", L"round(x,d)", L"> ", L">=", L"< ", L"<=", L"=", L"<> ", L"and", L"or", L"not", L"xor", L"nand", L"nor", L"nxor", L"Psi(x) ", L"DNorm(x,μ,σ)", L"CNorm(x,m,d)", L"DPoisson(x,k)", L"CPoisson(x,k)", L"DBinom(k,n,x)", L"CBinom(k,n,x)", L"Si(x)", L"Ci(x)", L"FresnelS(x)", L"FresnelC(x)", L"J0(x)", L"Y0(x)", L"I0(x)", L"K0(x)", L"BesselJ(x,n)", L"BesselY(x,n)", L"BesselI(x,n)", L"BesselK(x,n)", L"HypGeom(x,a,b,c)", L"PolyCh(x,n)", L"PolyLe(x,n)", L"PolyLa(x,n)", L"PolyHe(x,n)", L"AiryA(x)   ", L"AiryB(x)  ", L"Elli1(x)", L"Elli2(x)  ", L"Erf(x)", L"gamma(x)", L"gammaln(x)", L"gammai(a,x)", L"digamma(x) psi(x)", L"beta(a,b)", L"betaI(x,a,b)", L"Ei(x)", L"Ein(x,n)", L"zeta(x)", L"Clip(x,a,b)   ", L"WTRI(t,p)", L"WSQR(t,p)", L"WRECT(t,p,d)", L"WTRAPEZ(t,p,d)", L"WSAW(t,p)", L"WRAISE(t,p)", L"WLIN(t,p,d)", L"WPULSE(t,p,d)", L"WSTEPS(t,p,n)", L"WEXP(t,p,a)", L"WEXPB(t,p,a)", L"WPULSEF(t,p,a)", L"WRING(t,p,a,fm)", L"WPARAB(t,p)", L"WRIPPLE(t,p,a)", L"WAM(t,fo,fm,m)", L"WFM(t,fo,fm,m)", L"Year(d)", L"Month(d)", L"Day(d)", L"Hour(d)", L"Minute(d)", L"Second(d)", L"DateSerial(a,m,d)", L"TimeSerial(h,m,s)", L"time#", L"date#", L"now#", L"Sum(a,b)", L"Mean(a,b)", L"Meanq(a,b)", L"Meang(a,b)", L"Var(a,b)", L"Varp(a,b)", L"Stdev(a,b)", L"Stdevp(a,b)", L"Step(x,a)"});
			this->lstBoxFunctions->Location = new System::Drawing::Point(305, 35);
			this->lstBoxFunctions->Name = L"lstBoxFunctions";
			this->lstBoxFunctions->Size = new System::Drawing::Size(130, 147);
			this->lstBoxFunctions->TabIndex = 2;
			this->lstBoxFunctions->SelectedIndexChanged += new System::EventHandler(this->lstBoxFunctions_SelectedIndexChanged);
			this->lstBoxFunctions->DoubleClick += new System::EventHandler(this->lstBoxFunctions_DoubleClick);
			// 
			// lblFunctions
			// 
			this->lblFunctions->AutoSize = true;
			this->lblFunctions->Location = new System::Drawing::Point(302, 12);
			this->lblFunctions->Name = L"lblFunctions";
			this->lblFunctions->Size = new System::Drawing::Size(118, 13);
			this->lblFunctions->TabIndex = 3;
			this->lblFunctions->Text = L"Functions: Double click";
			// 
			// btnClaculate
			// 
			this->btnClaculate->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnClaculate->Location = new System::Drawing::Point(369, 332);
			this->btnClaculate->Name = L"btnClaculate";
			this->btnClaculate->Size = new System::Drawing::Size(77, 24);
			this->btnClaculate->TabIndex = 5;
			this->btnClaculate->Text = L"Calculate";
			this->btnClaculate->UseVisualStyleBackColor = true;
			this->btnClaculate->Click += new System::EventHandler(this->btnClaculate_Click);
			// 
			// btnClose
			// 
			this->btnClose->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnClose->Location = new System::Drawing::Point(369, 379);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = new System::Drawing::Size(77, 24);
			this->btnClose->TabIndex = 6;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = true;
			this->btnClose->Click += new System::EventHandler(this->btnClose_Click);
			// 
			// btnPlus
			// 
			this->btnPlus->Location = new System::Drawing::Point(305, 188);
			this->btnPlus->Name = L"btnPlus";
			this->btnPlus->Size = new System::Drawing::Size(26, 21);
			this->btnPlus->TabIndex = 7;
			this->btnPlus->Text = L"+";
			this->btnPlus->UseVisualStyleBackColor = true;
			// 
			// btnDivide
			// 
			this->btnDivide->Location = new System::Drawing::Point(401, 188);
			this->btnDivide->Name = L"btnDivide";
			this->btnDivide->Size = new System::Drawing::Size(26, 21);
			this->btnDivide->TabIndex = 9;
			this->btnDivide->Text = L"/";
			this->btnDivide->UseVisualStyleBackColor = true;
			// 
			// btnMultiply
			// 
			this->btnMultiply->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 9.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(0)));
			this->btnMultiply->Location = new System::Drawing::Point(369, 188);
			this->btnMultiply->Name = L"btnMultiply";
			this->btnMultiply->Size = new System::Drawing::Size(26, 21);
			this->btnMultiply->TabIndex = 10;
			this->btnMultiply->Text = L" * ";
			this->btnMultiply->UseVisualStyleBackColor = true;
			// 
			// btnMinus
			// 
			this->btnMinus->Location = new System::Drawing::Point(337, 188);
			this->btnMinus->Name = L"btnMinus";
			this->btnMinus->Size = new System::Drawing::Size(26, 21);
			this->btnMinus->TabIndex = 11;
			this->btnMinus->Text = L"-";
			this->btnMinus->UseVisualStyleBackColor = true;
			// 
			// lblDestinationFieldTitle
			// 
			this->lblDestinationFieldTitle->AutoSize = true;
			this->lblDestinationFieldTitle->Location = new System::Drawing::Point(15, 212);
			this->lblDestinationFieldTitle->Name = L"lblDestinationFieldTitle";
			this->lblDestinationFieldTitle->Size = new System::Drawing::Size(105, 13);

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
