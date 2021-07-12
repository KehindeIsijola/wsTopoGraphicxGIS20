//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "MapWindow.Forms.AttributeCalculator.h"
#include "FunClass.h"
#include "MapWindow.Forms.AddNewColum.h"
#include "MapWindow.Forms.CalculatorUserGuide.h"

using namespace MapWindow::Data;
namespace MapWindow
{
	namespace Forms
	{

		AttributeCalculator::AttributeCalculator()
		{
			InitializeComponent();
		}

		std::wstring AttributeCalculator::getExpression() const
		{
			return _expression;
		}

		void AttributeCalculator::setExpression(const std::wstring &value)
		{
			_expression = value;
		}

		IFeatureSet *AttributeCalculator::getFeatureSet() const
		{
			return _fs;
		}

		void AttributeCalculator::setFeatureSet(IFeatureSet *value)
		{
			_fs = value;
		}

		void AttributeCalculator::LoadTableField(std::vector<std::wstring> &list)
		{
			_fields = list;
			comDestFieldComboBox->Items->Add(L"New Field");
			for (auto st : list)
			{
				lstViewFields->Items->Add(st + L"\n");
				comDestFieldComboBox->Items->Add(st);
			}
		}

		void AttributeCalculator::DisplyExpression()
		{
			rtxtComputaion->Text = _expression;
		}

		void AttributeCalculator::btnClose_Click(std::any sender, EventArgs *e)
		{
			Hide();
		}

		void AttributeCalculator::btnClaculate_Click(std::any sender, EventArgs *e)
		{
			std::wstring expression = rtxtComputaion->Text;
			ParExp(expression);
		}

		void AttributeCalculator::ParExp(const std::wstring &exp)
		{
			const std::wstring fun1Full = std::wstring(L"Abs( Atan( Cos( Exp( Fix( Int( Ln( Log( Rnd( Sgn( Sin( Sqr( Cbr( Tan( Acos( Asin( ") + L"Cosh( Sinh( Tanh( Acosh( Asinh( Atanh( Fact( Not( Erf( Gamma( Gammaln( Digamma( Zeta( Ei( " + L"csc( sec( cot( acsc( asec( acot( csch( sech( coth( acsch( asech( acoth( Dec( Rad( Deg( Grad(";
			const std::wstring fun2Full = L"Comb( Max( Min( Mcm( Mcd( Lcm( Gcd( Mod( And( Or( Xor( Beta( Root( Round( Nand( Nor( NXor(";
			int numPart = 0;
			std::vector<wchar_t> seperators = {L'[', L']', L' ', L','};
			std::vector<std::wstring> split = exp.Split(seperators, StringSplitOptions::None);
			int noOfSplit = split.Count();
			std::vector<FunClass*> functionClsArr(noOfSplit); //assign no of arg to no of split string
			FunClass *tempClass;
			int num = 0;
			bool IsFunctionEndingBracket = false;
			std::wstring st;
			for (int i = 0; i < noOfSplit; i++)
			{
				bool isField = false;
				st = split[i];
				st = StringHelper::trim(st);
//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//				switch (st)
//ORIGINAL LINE: case (""):
				if (st == (L"")) //skip space
				{
				}
//ORIGINAL LINE: case (" "):
				else if (st == (L" "))
				{
				}
//ORIGINAL LINE: case (","):
				else if (st == (L","))
				{
				}
//ORIGINAL LINE: case ("("):
				else if (st == (L"(") || st == (L"{")) //process Open Bracket
				{
						numPart++;

				}
//ORIGINAL LINE: case (")"):
				else if (st == (L")") || st == (L"}")) //process Closed Bracket
				{
							if (st == L")" && i > 1) //consider closing functions
							{
								//check it is normal closing bracket or function closing bracket
								num = i;
								for (int l = i - 1; l > -1; l--)
								{
									if (functionClsArr[l] != nullptr)
									{
										num--;
										if (functionClsArr[l] != nullptr)
										{
											if (functionClsArr[l]->getNoOfArg() == 1 && num == i - 2) //mono function
											{
												IsFunctionEndingBracket = true;
												break;
											}
											else if (functionClsArr[l]->getNoOfArg() == 3 && num == i - 3) //di function
											{
												IsFunctionEndingBracket = true;
												break;
											}
										}

									}
								}

							}
							if (IsFunctionEndingBracket == false)
							{
								numPart -= 1;
							}
							else //No need to subtract
							{
								IsFunctionEndingBracket = false;
							}
							if (numPart < 0)
							{
								throw std::invalid_argument(MessageStrings::TooManyClosingBrackets);
							}

				}
//ORIGINAL LINE: case ("+"):
				else if (st == (L"+") || st == (L"-"))
				{
						std::wstring preSt = split[i - 1];
						if (CheckExpo(preSt))
						{
							tempClass = new FunClass(L"exp", i);
							tempClass->setPriorityLevel(8 + numPart * 10);
							functionClsArr[i] = tempClass;
							functionClsArr[i]->setNoOfArg(1);
						}
						else
						{
							tempClass = new FunClass(st, i);
							tempClass->setPriorityLevel(2 + numPart * 10);
							functionClsArr[i] = tempClass;
							functionClsArr[i]->setNoOfArg(2);
						}

				}
//ORIGINAL LINE: case ("*"):
				else if (st == (L"*") || st == (L"/"))
				{
						tempClass = new FunClass(st, i);
						tempClass->setPriorityLevel(3 + numPart * 10);
						functionClsArr[i] = tempClass;
						functionClsArr[i]->setNoOfArg(2);

				}
//ORIGINAL LINE: case ("^"):
				else if (st == (L"^"))
				{
						tempClass = new FunClass(st, i);
						tempClass->setPriorityLevel(4 + numPart * 10);
						functionClsArr[i] = tempClass;
						//functionClsArr[i].PreviousArgument = functionClsArr[i - 1].functionName;
						//functionClsArr[i].NextArgument = functionClsArr[i + 1].functionName;
						functionClsArr[i]->setNoOfArg(2);

				}
//ORIGINAL LINE: case ("%"):
				else if (st == (L"%"))
				{
						tempClass = new FunClass(st, i);
						tempClass->setPriorityLevel(4 + numPart * 10);
						functionClsArr[i] = tempClass;
						functionClsArr[i]->setNoOfArg(2);


				}
//ORIGINAL LINE: case ("!"):
				else if (st == (L"!"))
				{
						tempClass = new FunClass(L"fact(", i);

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
