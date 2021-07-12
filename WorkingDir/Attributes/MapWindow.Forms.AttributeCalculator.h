#pragma once

//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#define _USE_MATH_DEFINES
#include <string>
#include <vector>
#include <cmath>
#include <stdexcept>
#include <any>
#include "stringhelper.h"
#include "tangible_event.h"
#include "floating_point_to_integer.h"

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The core libraries for the MapWindow 6.0 project.
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is MapWindow.dll
//
// The Initial Developer of this Original Code is Kandasamy Prasanna. Created in 09/11/09.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//     Name         Date           Comments
// --------------------------------------------------------------------------------------------------------
// Ted Dunsford | 9/11/2009  |  Cleaned up the code conventions using re-sharper 
//********************************************************************************************************
using namespace MapWindow::Data;

namespace MapWindow
{
	namespace Forms
	{
		/// <summary>
		/// Presumably a form for performing calculations
		/// </summary>
		class AttributeCalculator : public System::Windows::Forms::Form
		{
		private:
			static constexpr double E = Math::E;
			std::wstring _expression;
			std::vector<std::wstring> _fields;
			IFeatureSet *_fs;

			/// <summary>
			/// Occurs whenever the user Added new field to the table
			/// </summary>
		public:
			TangibleEvent<EventHandler> *NewFieldAdded = new TangibleEvent<EventHandler>();


			/// <summary>
			/// this form will show to user to algebra calculation 
			/// with attribute fields and user can save it back in attribute table.
			/// </summary>
			virtual ~AttributeCalculator()
			{
				this->Dispose(true);

				delete _fs;
				delete components;
				delete lblFieldTitle;
				delete lstBoxFunctions;
				delete lblFunctions;
				delete btnClaculate;
				delete btnClose;
				delete btnPlus;
				delete btnDivide;
				delete btnMultiply;
				delete btnMinus;
				delete lblDestinationFieldTitle;
				delete comDestFieldComboBox;
				delete lblAssignment;
				delete rtxtComputaion;
				delete linkLabel1;
				delete lblComputaion;
				delete lstViewFields;
			}

			AttributeCalculator();
	//		#region parameters
			/// <summary>
			/// set or get the Expression of computation.  
			/// </summary>
			std::wstring getExpression() const;
			void setExpression(const std::wstring &value);

			/// <summary>
			/// get or set dataset
			/// </summary>
			IFeatureSet *getFeatureSet() const;
			void setFeatureSet(IFeatureSet *value);
	//		#endregion

	//		#region Methods
			/// <summary>
			/// This will load the attribute field in Table Field.
			/// </summary>
			/// <param name="list"></param>
			void LoadTableField(std::vector<std::wstring> &list);

			/// <summary>
			/// This will display the Expression in RichText box
			/// </summary>
			void DisplyExpression();

	//		#endregion



		private:
			void btnClose_Click(std::any sender, EventArgs *e);

			void btnClaculate_Click(std::any sender, EventArgs *e);


	//		#region Expression Handle


			/// <summary>
			/// Tral: This will divide the string to relavent functions level
			/// </summary>
			/// <param name="exp"></param>
			/// <returns></returns>
			void ParExp(const std::wstring &exp);

			/// <summary>
			/// This will check and return the column index as given field name or -1 for not find.
			/// </summary>
			/// <param name="arg"></param>
			/// <returns></returns>
			int FindFieldInDataTable(const std::wstring &arg);


			bool CreateNewColumn();

			/// <summary>
			/// This will activate the NewFieldAdded event
			/// </summary>
		protected:
			virtual void OnNewFieldAdded();



	//		#region Get Token Number
			/// <summary>
			/// this give the relavent token no
			/// </summary>
			/// <param name="subExp">Function Name</param>
			/// <returns></returns>
		private:
			static int GetTokenNo(const std::wstring &subExp);
	//		#endregion

	//		#region Evaluate functiion
			//This will perform single function calculation.

			static double EvaluateFunction(int index, double a, double b);

			static double RoundFunction(double x, double d);

			static double AcosFunction(double a);

			static double AsinFunction(double a);

			/// <summary>
			/// exponential integral Ei(x) for x >0.
			/// </summary>
			/// <param name="x"></param>
			/// <returns></returns>
			static double ExpIntegr(double x);

			/// <summary>
			/// Riemman's zeta function
			/// </summary>
			/// <param name="x"></param>
			/// <returns></returns>
			static double Zeta(double x);

			/// <summary>
			/// beta function
			/// </summary>
			/// <param name="z"></param>
			/// <param name="w"></param>
			/// <returns></returns>
			static double Beta(double z, double w);

			/// <summary>
			/// Calculate the Factorial in given number
			/// </summary>
			/// <param name="n"></param>
			/// <returns></returns>
			static double Fact(double n);

			/// <summary>
			/// combination n objects, k classes
			/// </summary>
			/// <param name="a"></param>
			/// <param name="b"></param>
			/// <returns></returns>
			static double Comb(double a, double b);

			/// <summary>
			/// FIdx the MCD between two integer numbers
			/// </summary>
			/// <param name="a"></param>
			/// <param name="b"></param>
			/// <returns></returns>
			static double MCD(double a, double b);

			/// <summary>
			/// FIdx the mcm between two integer numbers
			/// </summary>
			/// <param name="a"></param>
			/// <param name="b"></param>
			/// <returns></returns>
			static double Mcm(double a, double b);

			/// <summary>
			/// error distribution function
			/// </summary>
			/// <param name="x"></param>
			/// <returns></returns>
			static double Erf(double x);

			/// <summary>
			/// gamma function
			/// </summary>
			/// <returns></returns>
			static double Gamma();

			/// <summary>
			/// logarithm gamma function
			/// </summary>
			/// <returns></returns>
			static double GammaLn();

			/// <summary>
			/// digamma function
			/// </summary>
			/// <param name="x"></param>
			/// <returns></returns>
			static double Digamma(double x);

			/// <summary>
			/// gamma  - Lanczos approximation algorithm for gamma function
			/// </summary>
			/// <param name="mantissa"></param>
			/// <param name="expo"></param>
			static void GammaSplit(double &mantissa, int &expo);
	//		#endregion

	//		#region Check the argument in which category

			/// <summary>
			/// this will return true if string is Exponetial.eg 1.2E+2,
			/// </summary>
			/// <param name="arg"></param>
			/// <returns></returns>
			static bool CheckExpo(const std::wstring &arg);

			/// <summary>
			/// check if argument is a symbolic constant then translate a symbolic Constant to its double value,
			/// </summary>
			/// <param name="arg"></param>
			/// <returns></returns>
			static double ConvSymbConst(const std::wstring &arg);

			/// <summary>
			/// accepts a string contains a measure like "2ms" ,"234.12Mhz", "0.1uF" , 12Km , etc and
			/// translate egu to multiplication factor
			/// [relaxed parsing: allow space between number and unit and allow numbers without units]
			/// </summary>
			/// <param name="arg"></param>
			/// <returns></returns>
			static double ConvEgu(const std::wstring &arg);

			/// <summary>
			/// check if argument is number
			/// x must have always the decimal point "123.756", ".0056", "1.3455E-12"
			/// </summary>
			/// <param name="arg"></param>
			/// <returns></returns>
			static bool IsNumeric(const std::wstring &arg);

			/// <summary>
			/// check if argument is ddmmss format degree
			/// converts a string dd°mm'ss" (degrees, minutes, seconds) into a decimal-degree angle
			/// </summary>
			/// <param name="arg"></param>
			/// <returns></returns>
			double CvDegree(const std::wstring &arg);

	//		#endregion

			void linkLabel1_LinkClicked(std::any sender, LinkLabelLinkClickedEventArgs *e);


	//		#endregion

			void lstViewFields_SelectedIndexChanged(std::any sender, EventArgs *e);

			void lstBoxFunctions_SelectedIndexChanged(std::any sender, EventArgs *e);

			void btnPlus_Click(std::any sender, EventArgs *e);

			void btnMinus_Click(std::any sender, EventArgs *e);

			void btnMultiply_Click(std::any sender, EventArgs *e);

			void btnDivide_Click(std::any sender, EventArgs *e);


			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer *components = nullptr;

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void Dispose(bool disposing);

	//		#region Windows Form Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
			void InitializeComponent();

			void lstBoxFunctions_DoubleClick(std::any sender, System::EventArgs *e);

			void lstViewFields_DoubleClick(std::any sender, System::EventArgs *e);

	//		#endregion

			System::Windows::Forms::Label *lblFieldTitle;
			System::Windows::Forms::ListBox *lstBoxFunctions;
			System::Windows::Forms::Label *lblFunctions;
			System::Windows::Forms::Button *btnClaculate;
			System::Windows::Forms::Button *btnClose;
			System::Windows::Forms::Button *btnPlus;
			System::Windows::Forms::Button *btnDivide;
			System::Windows::Forms::Button *btnMultiply;
			System::Windows::Forms::Button *btnMinus;
			System::Windows::Forms::Label *lblDestinationFieldTitle;
			System::Windows::Forms::ComboBox *comDestFieldComboBox;
			System::Windows::Forms::Label *lblAssignment;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
