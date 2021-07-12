#include "TopoGraphicxGIS.Forms.AttributeCalculator.h"
#include "FunClass.h"
#include "TopoGraphicxGIS.Forms.AddNewColum.h"
#include "TopoGraphicxGIS.Forms.CalculatorUserGuide.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Linq;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Data;
using namespace System::Text;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		AttributeCalculator::AttributeCalculator()
		{
			InitializeComponent();
		}

		String ^AttributeCalculator::Expression::get()
		{
			return _expression;
		}

		void AttributeCalculator::Expression::set(String ^value)
		{
			_expression = value;
		}

		IFeatureSet ^AttributeCalculator::FeatureSet::get()
		{
			return _fs;
		}

		void AttributeCalculator::FeatureSet::set(IFeatureSet ^value)
		{
			_fs = value;
		}

		void AttributeCalculator::LoadTableField(List<String^> ^list)
		{
			_fields = list;
			comDestFieldComboBox->Items->Add("New Field");
			for each (String ^st in list)
			{
				lstViewFields->Items->Add(st + "\n");
				comDestFieldComboBox->Items->Add(st);
			}
		}

		void AttributeCalculator::DisplyExpression()
		{
			rtxtComputaion->Text = _expression;
		}

		void AttributeCalculator::btnClose_Click(Object ^sender, EventArgs ^e)
		{
			Hide();
		}

		void AttributeCalculator::btnClaculate_Click(Object ^sender, EventArgs ^e)
		{
			String ^expression = rtxtComputaion->Text;
			ParExp(expression);
		}

		void AttributeCalculator::ParExp(String ^exp)
		{
			String ^ const fun1Full = "Abs( Atan( Cos( Exp( Fix( Int( Ln( Log( Rnd( Sgn( Sin( Sqr( Cbr( Tan( Acos( Asin( " + "Cosh( Sinh( Tanh( Acosh( Asinh( Atanh( Fact( Not( Erf( Gamma( Gammaln( Digamma( Zeta( Ei( " + "csc( sec( cot( acsc( asec( acot( csch( sech( coth( acsch( asech( acoth( Dec( Rad( Deg( Grad(";
			String ^ const fun2Full = "Comb( Max( Min( Mcm( Mcd( Lcm( Gcd( Mod( And( Or( Xor( Beta( Root( Round( Nand( Nor( NXor(";
			int numPart = 0;
			array<Char> ^seperators = gcnew array<Char> {'[', ']', ' ', ','};
			array<String^> ^split = exp->Split(seperators, StringSplitOptions::None);
			int noOfSplit = split->Count();
			array<FunClass^> ^functionClsArr = gcnew array<FunClass^>(noOfSplit); //assign no of arg to no of split string
			FunClass ^tempClass;
			int num = 0;
			bool IsFunctionEndingBracket = false;
			String ^st;
			for (int i = 0; i < noOfSplit; i++)
			{
				bool isField = false;
				st = split[i];
				st = st->Trim();
//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//				switch (st)
//ORIGINAL LINE: case (""):
				if (st == ("")) //skip space
				{
				}
//ORIGINAL LINE: case (" "):
				else if (st == (" "))
				{
				}
//ORIGINAL LINE: case (","):
				else if (st == (","))
				{
				}
//ORIGINAL LINE: case ("("):
				else if (st == ("(") || st == ("{")) //process Open Bracket
				{
						numPart++;

				}
//ORIGINAL LINE: case (")"):
				else if (st == (")") || st == ("}")) //process Closed Bracket
				{
							if (st == ")" && i > 1) //consider closing functions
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
											if (functionClsArr[l]->NoOfArg == 1 && num == i - 2) //mono function
											{
												IsFunctionEndingBracket = true;
												break;
											}
											else if (functionClsArr[l]->NoOfArg == 3 && num == i - 3) //di function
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
								throw gcnew ArgumentException(MessageStrings::TooManyClosingBrackets);
							}

				}
//ORIGINAL LINE: case ("+"):
				else if (st == ("+") || st == ("-"))
				{
						String ^preSt = split[i - 1];
						if (CheckExpo(preSt))
						{
							tempClass = gcnew FunClass("exp", i);
							tempClass->PriorityLevel = 8 + numPart * 10;
							functionClsArr[i] = tempClass;
							functionClsArr[i]->NoOfArg = 1;
						}
						else
						{
							tempClass = gcnew FunClass(st, i);
							tempClass->PriorityLevel = 2 + numPart * 10;
							functionClsArr[i] = tempClass;
							functionClsArr[i]->NoOfArg = 2;
						}

				}
//ORIGINAL LINE: case ("*"):
				else if (st == ("*") || st == ("/"))
				{
						tempClass = gcnew FunClass(st, i);
						tempClass->PriorityLevel = 3 + numPart * 10;
						functionClsArr[i] = tempClass;
						functionClsArr[i]->NoOfArg = 2;

				}
//ORIGINAL LINE: case ("^"):
				else if (st == ("^"))
				{
						tempClass = gcnew FunClass(st, i);
						tempClass->PriorityLevel = 4 + numPart * 10;
						functionClsArr[i] = tempClass;
						//functionClsArr[i].PreviousArgument = functionClsArr[i - 1].functionName;
						//functionClsArr[i].NextArgument = functionClsArr[i + 1].functionName;
						functionClsArr[i]->NoOfArg = 2;

				}
//ORIGINAL LINE: case ("%"):
				else if (st == ("%"))
				{
						tempClass = gcnew FunClass(st, i);
						tempClass->PriorityLevel = 4 + numPart * 10;
						functionClsArr[i] = tempClass;
						functionClsArr[i]->NoOfArg = 2;


				}
//ORIGINAL LINE: case ("!"):
				else if (st == ("!"))
				{
						tempClass = gcnew FunClass("fact(", i);
						tempClass->PriorityLevel = 7 + numPart * 10;
						functionClsArr[i] = tempClass;
						functionClsArr[i]->NoOfArg = 1;
						functionClsArr[i]->NextArgument = functionClsArr[i - 1]->FunctionName;

				}
//ORIGINAL LINE: case (";"):
				else if (st == (";")) //comes from bivariate function f(x;y)
				{
				}
//ORIGINAL LINE: case ("|"):
				else if (st == ("|")) //absolute symbol |.|
				{
						if (IsNumeric(split[i - 1])) //ending absolte symbol
						{
							numPart--;
							if (numPart < 0)
							{
								throw gcnew ArgumentException(MessageStrings::TooManyClosingBrackets);
							}
						}
						else //start absolute
						{
							numPart++;
							tempClass = gcnew FunClass(st, i);
							tempClass->PriorityLevel = numPart * 10;
							functionClsArr[i] = tempClass;
							functionClsArr[i]->NoOfArg = 1;
						}

				}
//ORIGINAL LINE: case ("="):
				else if (st == ("=") || st == ("<") || st == (">"))
				{
						tempClass = gcnew FunClass(st, i);
						tempClass->PriorityLevel = 1 + numPart * 10;
						functionClsArr[i] = tempClass;
						functionClsArr[i]->NoOfArg = 2;

				}
//ORIGINAL LINE: case ("X"):
				else if (st == ("X") || st == ("x") || st == ("Y") || st == ("y") || st == ("Z") || st == ("z")) //Not use full in practical
				{
						if (IsNumeric(split[i + 1]))
						{
							tempClass = gcnew FunClass("*", i);
							tempClass->PriorityLevel = 3 + numPart * 10;
							functionClsArr[i] = tempClass;
							functionClsArr[i]->NoOfArg = 2;
						}

				}
				else
				{
						if (IsNumeric(st)) //Check with Numeric number
						{
							if (st->IndexOf(")", st->Length - 1) == st->Length - 1 && st->Length > 1) //this will check the following 24).closing bracket with out space in between
							{
								st = st->Remove(st->Length - 1, 1);
								st = st->Trim();
								//check it is normal closing bracket or function closing bracket
								num = i;
								for (int l = i - 1; l > -1; l--)
								{
									if (functionClsArr[l] != nullptr)
									{
										num--;
										if (functionClsArr[l] != nullptr)
										{
											if (functionClsArr[l]->NoOfArg == 1 && num == i - 1) //mono function
											{
												IsFunctionEndingBracket = true;
												break;
											}
											else if (functionClsArr[l]->NoOfArg == 3 && num == i - 2) //di function
											{
												IsFunctionEndingBracket = true;
												break;
											}
										}

									}
								}
								if (IsFunctionEndingBracket == false)
								{
									numPart--;
								}
								else
								{
									IsFunctionEndingBracket = false;
								}
							}
							tempClass = gcnew FunClass(st, i);
							tempClass->PriorityLevel = 0;
							functionClsArr[i] = tempClass;
							functionClsArr[i]->NoOfArg = 0;
							break;
						}

						if (st->IndexOf("(", 0) == 0 && st->Length > 1) //this will check the following 24).starting bracket with out space in between
						{
							st = st->Remove(0, 1);
							st = st->Trim();
							numPart++;

							tempClass = gcnew FunClass(st, i);
							tempClass->PriorityLevel = 0;
							functionClsArr[i] = tempClass;
							functionClsArr[i]->NoOfArg = 0;
							break;

						}
						if (fun1Full->ToLower()->Contains(st->ToLower())) //MonoVariable function
						{
							tempClass = gcnew FunClass(st, i);
							tempClass->PriorityLevel = 9 + numPart * 10;
							functionClsArr[i] = tempClass;
							functionClsArr[i]->NoOfArg = 1;
							break;
						}
						if (fun2Full->ToLower()->Contains(st->ToLower())) //BiVariable function
						{
							tempClass = gcnew FunClass(st, i);
							tempClass->PriorityLevel = 9 + numPart * 10;
							functionClsArr[i] = tempClass;
							functionClsArr[i]->NoOfArg = 3; //mean it need to take next two arguments but in between ";" sysmbol
							break;
						}
						for each (String ^field in _fields)
						{
							if (st == field)
							{
								tempClass = gcnew FunClass(st, i);
								tempClass->PriorityLevel = 0;
								functionClsArr[i] = tempClass;
								functionClsArr[i]->NoOfArg = 0;
								isField = true;
								break;
							}
						}
						if (isField == false)
						{
							MessageBox::Show("Unregonize format");
							return;
						}
				}
			}

			int count = 0; //index after filtered
			//sort the array.
			List<FunClass^> ^templist1 = gcnew List<FunClass^>();
			for each (FunClass ^funcls in functionClsArr)
			{
				if (funcls != nullptr)
				{
					funcls->Index = count;
					templist1->Add(funcls);
					count++;
				}
			}

			int noOfArr = templist1->Count;
			//assign the relavent variables
			for (int i = 0; i < noOfArr; i++)
			{
				if (templist1[i]->NoOfArg == 1)
				{
					if (i < noOfArr - 1 && templist1[i]->NextArgument == nullptr)
					{
						templist1[i]->NextArgument = templist1[i + 1]->FunctionName;
					}
				}
				else if (templist1[i]->NoOfArg == 2)
				{
					if (i < noOfArr - 1)
					{
						templist1[i]->NextArgument = templist1[i + 1]->FunctionName;
					}
					if (i > 0)
					{
						templist1[i]->PreviousArgument = templist1[i - 1]->FunctionName;
					}
				}
				else if (templist1[i]->NoOfArg == 3) //need to modify to handle continues two arguments
				{
					if (i < noOfArr - 2)
					{
						templist1[i]->PreviousArgument = templist1[i + 1]->FunctionName;
						templist1[i]->NextArgument = templist1[i + 2]->FunctionName;
					}
				}
			}

			//sort according to Priority Level
			for (int a = 1; a < noOfArr; a++)
			{
				if (templist1[a]->PriorityLevel > templist1[a - 1]->PriorityLevel)
				{
					//int b = a;
					for (int c = a; c > 0; c--)
					{
						if (templist1[c]->PriorityLevel > templist1[c - 1]->PriorityLevel)
						{
							tempClass = templist1[c];
							templist1[c] = templist1[c - 1];
							templist1[c - 1] = tempClass;
						}
					}
				}
			}

			//arrange operation next to priveios prority level operation in same prority level oprations
			for (int a = 2; a < noOfArr; a++)
			{
				if (templist1[a]->PriorityLevel == templist1[a - 1]->PriorityLevel && templist1[a]->PriorityLevel > 0)
				{
					if (a > 1) //Atleast 3 operations need, 1 higher prority and 2 same prorities
					{
						if (templist1[a - 2]->Index > templist1[a]->Index)
						{
							if (templist1[a]->Index > templist1[a - 1]->Index)
							{
								tempClass = templist1[a];
								templist1[a] = templist1[a - 1];
								templist1[a - 1] = tempClass;
							}
						}
						else if (templist1[a - 2]->Index < templist1[a]->Index)
						{
							if (templist1[a]->Index < templist1[a - 1]->Index)
							{
								tempClass = templist1[a];
								templist1[a] = templist1[a - 1];
								templist1[a - 1] = tempClass;
							}
						}
					}
				}
			}


			//take selected destination field from combo box
			int destinationCol = comDestFieldComboBox->SelectedIndex;
			if (destinationCol == -1) //set to new field if user not selected
			{
				destinationCol = 0;
			}
			if (destinationCol == 0) //create new field
			{
				if (CreateNewColumn() == false)
				{
					return;
				}

				destinationCol = FeatureSet->DataTable->Columns->Count; //point the last field
			}

			//execute the equation through records
			for (int i = 0; i < _fs->DataTable->Rows->Count; i++)
			{
				double finanalVal = 1.0;
				double val;
				String ^arg1;
				if (noOfArr > 1)
				{
					for (int a = 0; a < noOfArr; a++)
					{
						if (templist1[a]->NoOfArg == 0) //check it is argument.
						{
							continue;
						}

						bool isField1 = false;
						bool isField2 = false;
						bool isArgAssign = false;
						bool noNeedToAssign = false;
						double argVal1 = 0.0;
						double argVal2 = 0.0;
						val = 0.0;
						int colField1 = 0; //save the colum index of the field


						if (templist1[a]->NoOfArg == 1) //mono argument function
						{
							arg1 = templist1[a]->NextArgument;
							if (IsNumeric(arg1) == false) //Get the field from data table
							{
								for (int j = 0; j < _fields->Count; j++)
								{
									if (arg1 == _fields[j])
									{
										colField1 = j;
										isField1 = true;
										break;
									}
								}
							}

							if (isField1)
							{
								argVal1 = Convert::ToDouble(_fs->DataTable->Rows[i][colField1]);
							}
							else if (IsNumeric(arg1))
							{
								argVal1 = Convert::ToDouble(arg1);
							}
							else
							{
								throw gcnew ArgumentException(MessageStrings::ParameterInvalid);

							}

							val = EvaluateFunction(GetTokenNo(templist1[a]->FunctionName), argVal1, 0.0); //EXECUTE operation
							templist1[a]->Value = val;
							finanalVal = finanalVal * val;

						}
						else
						{
							String ^arg2;
							if ((templist1[a]->NoOfArg == 2)) //operator
							{
								arg1 = templist1[a]->PreviousArgument;
								arg2 = templist1[a]->NextArgument;
								if (IsNumeric(arg1) == false) //Get the field from data table
								{
									for (int j = 0; j < _fields->Count; j++) //check in the field of datatable
									{
										if (arg1 == _fields[j])
										{
											colField1 = j;
											isField1 = true;
											break;
										}
									}
								}

								if (a > 0) //take the value from previous operation
								{
									for (int r = a; r > -1; r--) //go through previous calculated functions
									{
										if (isArgAssign == true || noNeedToAssign == true)
										{
											break;
										}
										if (templist1[a]->Index > templist1[r]->Index) //check the prority in left side
										{
											for (int b = a; b < noOfArr; b++) // this will check the rest operation that in between current and Previous prority operation
											{
												if (templist1[a]->Index - 2 == templist1[b]->Index && templist1[b]->NoOfArg > 0)
												{
													noNeedToAssign = true;
													break;
												}
											}
											if (templist1[r]->Value != 0 && noNeedToAssign == false)
											{
												argVal1 = templist1[r]->Value;
												isArgAssign = true;
												break;
											}
										}
									}
								}
								if (isField1 && isArgAssign == false)
								{
									argVal1 = Convert::ToDouble(_fs->DataTable->Rows[i][colField1]);
								}
								else if (IsNumeric(arg1) && isArgAssign == false)
								{
									argVal1 = Convert::ToDouble(arg1);
								}
								else if (isArgAssign == false)
								{
									throw gcnew ArgumentException(MessageStrings::ParameterInvalid);
								}

								isArgAssign = false; //reset flag
								noNeedToAssign = false;

								if (IsNumeric(arg2) == false) //Get the field from data table
								{
									for (int j = 0; j < _fields->Count; j++) //check in the field of datatable
									{
										if (arg2 == _fields[j])
										{
											isField2 = true;
											break;
										}
									}
								}

								if (a > 0) //take the value from previous operation
								{
									for (int r = a; r > -1; r--) //go through previous calculated functions
									{
										if (isArgAssign == true || noNeedToAssign == true)
										{
											break;
										}
										if (templist1[a]->Index < templist1[r]->Index) //check the prority in right side
										{
											//Take only if it is next opration
											for (int b = a; b < noOfArr; b++) // this will check the rest operation that in between current and Previous prority operation
											{
												if (templist1[a]->Index == templist1[b]->Index - 2 && templist1[b]->NoOfArg > 0)
												{
													noNeedToAssign = true;
												}
												break;
											}
											if (templist1[r]->Value != 0 && noNeedToAssign == false)
											{
												argVal2 = templist1[r]->Value;
												isArgAssign = true;
												break;
											}
										}
									}
								}
								if (isField2 && isArgAssign == false)
								{
									argVal2 = Convert::ToDouble(_fs->DataTable->Rows[i][colField1]);
								}
								else if (IsNumeric(arg2) && isArgAssign == false)
								{
									argVal2 = Convert::ToDouble(arg2);
								}
								else if (isArgAssign == false)
								{
									argVal2 = 0.0;
								}

								//execute the operation
								val = EvaluateFunction(GetTokenNo(templist1[a]->FunctionName), argVal1, argVal2);
								templist1[a]->Value = val;
								finanalVal = val;

							}
							else if ((templist1[a]->NoOfArg == 3)) //di argument function
							{
								arg1 = templist1[a]->PreviousArgument;
								arg2 = templist1[a]->NextArgument;
								if (IsNumeric(arg1) == false) //Get the field from data table
								{
									for (int j = 0; j < _fields->Count; j++) //check in the field of datatable
									{
										if (arg1 == _fields[j])
										{
											colField1 = j;
											isField1 = true;
											break;
										}
									}
								}

								if (isField1)
								{
									argVal1 = Convert::ToDouble(_fs->DataTable->Rows[i][colField1]);
								}
								else if (IsNumeric(arg1))
								{
									argVal1 = Convert::ToDouble(arg1);
								}
								else
								{
									throw gcnew ArgumentException(MessageStrings::ParameterInvalid);
								}

								if (IsNumeric(arg2) == false) //Get the field from data table
								{
									for (int j = 0; j < _fields->Count; j++) //check in the field of datatable
									{
										if (arg2 == _fields[j])
										{
											isField2 = true;
											break;
										}
									}
								}

								if (isField2)
								{
									argVal2 = Convert::ToDouble(_fs->DataTable->Rows[i][colField1]);
								}
								else if (IsNumeric(arg2))
								{
									argVal2 = Convert::ToDouble(arg2);
								}
								else
								{
									throw gcnew ArgumentException(MessageStrings::ParameterInvalid);
								}

								//execute the operation
								val = EvaluateFunction(GetTokenNo(templist1[a]->FunctionName), argVal1, argVal2);
								templist1[a]->Value = val;
								finanalVal = val;
							}
						}
					} //loop through all operation
				}
				else if (noOfArr == 1 && templist1[0]->NoOfArg == 0) //Simple case only one variable or one argument
				{
					arg1 = templist1[0]->FunctionName;
					int colField1 = FindFieldInDataTable(arg1);
					if (colField1 != -1) //Field inside the table
					{
						finanalVal = Convert::ToDouble(_fs->DataTable->Rows[i][colField1]);
					}
					else if (IsNumeric(arg1))
					{
						finanalVal = Convert::ToDouble(arg1);
					}
					else
					{
						throw gcnew ArgumentException(MessageStrings::ParameterInvalid);
					}

				}
				else
				{
					MessageBox::Show("There is no argument");
					return;
				}

				//Save the final value to the field under attribute
				if (_fs->DataTable->Columns[destinationCol - 1]->DataType == double::typeid)
				{
					_fs->DataTable->Rows[i][destinationCol - 1] = finanalVal;
				}
				else if (_fs->DataTable->Columns[destinationCol - 1]->DataType == String::typeid)
				{
					_fs->DataTable->Rows[i][destinationCol - 1] = Convert::ToString(finanalVal);
				}
				else if (_fs->DataTable->Columns[destinationCol - 1]->DataType == int::typeid)
				{
					_fs->DataTable->Rows[i][destinationCol - 1] = Convert::ToInt32(finanalVal);
				}
				else
				{
					throw gcnew ArgumentException(MessageStrings::IncompatibleDestinationField);
				}

			} //Loop through records
			//_fs.Save();
			Hide();
		   // MessageBox.Show(MessageStrings.ToSave);

			return;
		}

		int AttributeCalculator::FindFieldInDataTable(String ^arg)
		{
			for (int j = 0; j < _fields->Count; j++) //check in the field of datatable
			{
				if (arg == _fields[j])
				{
					return j;
				}
			}
			return -1;
		}

		bool AttributeCalculator::CreateNewColumn()
		{
			AddNewColum ^addCol = gcnew AddNewColum();
			if (addCol->ShowDialog() == System::Windows::Forms::DialogResult::OK)
			{
				_fs->DataTable->Columns->Add(addCol->Name, addCol->Type);
				OnNewFieldAdded();
			}
			return true;
		}

		void AttributeCalculator::OnNewFieldAdded()
		{
			NewFieldAdded(this, gcnew EventArgs());
		}

		int AttributeCalculator::GetTokenNo(String ^subExp)
		{
			subExp = subExp->Trim();
			int tok;
//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//			switch (subExp.ToLower())
//ORIGINAL LINE: case ("+"):
			if (subExp->ToLower() == ("+"))
			{
					tok = 0;
			}
//ORIGINAL LINE: case ("-"):
			else if (subExp->ToLower() == ("-"))
			{
					tok = 1;
			}
//ORIGINAL LINE: case ("*"):
			else if (subExp->ToLower() == ("*"))
			{
					tok = 2;
			}
//ORIGINAL LINE: case ("/"):
			else if (subExp->ToLower() == ("/"))
			{
					tok = 3;
			}
//ORIGINAL LINE: case ("%"):
			else if (subExp->ToLower() == ("%"))
			{
					tok = 4;
				//case ("\") : tok=5;
				//break;
			}
//ORIGINAL LINE: case ("^"):
			else if (subExp->ToLower() == ("^"))
			{
					tok = 6;
			}
//ORIGINAL LINE: case ("abs("):
			else if (subExp->ToLower() == ("abs("))
			{
					tok = 7;
			}
//ORIGINAL LINE: case ("atan("):
			else if (subExp->ToLower() == ("atan("))
			{
					tok = 8;
			}
//ORIGINAL LINE: case ("cos("):
			else if (subExp->ToLower() == ("cos("))
			{
					tok = 9;
			}
//ORIGINAL LINE: case ("sin("):
			else if (subExp->ToLower() == ("sin("))
			{
					tok = 10;
			}
//ORIGINAL LINE: case ("exp("):
			else if (subExp->ToLower() == ("exp("))
			{
					tok = 11;
				//case ("exp(") : tok=12;
				//    break;
			}
//ORIGINAL LINE: case ("fix("):
			else if (subExp->ToLower() == ("fix("))
			{
					tok = 13;
			}
//ORIGINAL LINE: case ("int("):
			else if (subExp->ToLower() == ("int("))
			{
					tok = 14;
			}
//ORIGINAL LINE: case ("dec("):
			else if (subExp->ToLower() == ("dec("))
			{
					tok = 67;
			}
//ORIGINAL LINE: case ("ln("):
			else if (subExp->ToLower() == ("ln("))
			{
					tok = 15;
			}
//ORIGINAL LINE: case ("log("):
			else if (subExp->ToLower() == ("log("))
			{
					tok = 16;
			}
//ORIGINAL LINE: case ("rnd("):
			else if (subExp->ToLower() == ("rnd("))
			{
					tok = 17;
			}
//ORIGINAL LINE: case ("sgn("):
			else if (subExp->ToLower() == ("sgn("))
			{
					tok = 18;
			}
//ORIGINAL LINE: case ("sqr("):
			else if (subExp->ToLower() == ("sqr("))
			{
					tok = 19;
			}
//ORIGINAL LINE: case ("cbr("):
			else if (subExp->ToLower() == ("cbr("))
			{
					tok = 65;
			}
//ORIGINAL LINE: case ("tan("):
			else if (subExp->ToLower() == ("tan("))
			{
					tok = 20;
			}
//ORIGINAL LINE: case ("acos("):
			else if (subExp->ToLower() == ("acos("))
			{
					tok = 21;
			}
//ORIGINAL LINE: case ("asin("):
			else if (subExp->ToLower() == ("asin("))
			{
					tok = 22;
			}
//ORIGINAL LINE: case ("cosh("):
			else if (subExp->ToLower() == ("cosh("))
			{
					tok = 23;
			}
//ORIGINAL LINE: case ("sinh("):
			else if (subExp->ToLower() == ("sinh("))
			{
					tok = 24;
			}
//ORIGINAL LINE: case ("tanh("):
			else if (subExp->ToLower() == ("tanh("))
			{
					tok = 25;
			}
//ORIGINAL LINE: case ("acosh("):
			else if (subExp->ToLower() == ("acosh("))
			{
					tok = 26;
			}
//ORIGINAL LINE: case ("asinh("):
			else if (subExp->ToLower() == ("asinh("))
			{
					tok = 27;
			}
//ORIGINAL LINE: case ("atanh("):
			else if (subExp->ToLower() == ("atanh("))
			{
					tok = 28;
			}
//ORIGINAL LINE: case ("root("):
			else if (subExp->ToLower() == ("root("))
			{
					tok = 66;
			}
//ORIGINAL LINE: case ("mod("):
			else if (subExp->ToLower() == ("mod("))
			{
					tok = 29;
			}
//ORIGINAL LINE: case ("!"):
			else if (subExp->ToLower() == ("!") || subExp->ToLower() == ("fact("))
			{
					tok = 30;
			}
//ORIGINAL LINE: case ("comb("):
			else if (subExp->ToLower() == ("comb("))
			{
					tok = 31;
			}
//ORIGINAL LINE: case ("min("):
			else if (subExp->ToLower() == ("min("))
			{
					tok = 32;
			}
//ORIGINAL LINE: case ("max("):
			else if (subExp->ToLower() == ("max("))
			{
					tok = 33;
			}
//ORIGINAL LINE: case ("gcd("):
			else if (subExp->ToLower() == ("gcd(") || subExp->ToLower() == ("mcd("))
			{
					tok = 34;
			}
//ORIGINAL LINE: case ("mcm("):
			else if (subExp->ToLower() == ("mcm(") || subExp->ToLower() == ("lcm("))
			{
					tok = 35;
			}
//ORIGINAL LINE: case (">"):
			else if (subExp->ToLower() == (">"))
			{
					tok = 36;
			}
//ORIGINAL LINE: case (">="):
			else if (subExp->ToLower() == (">=") || subExp->ToLower() == ("=>"))
			{
					tok = 37;
			}
//ORIGINAL LINE: case ("<"):
			else if (subExp->ToLower() == ("<"))
			{
					tok = 38;
			}
//ORIGINAL LINE: case ("<="):
			else if (subExp->ToLower() == ("<=") || subExp->ToLower() == ("=<"))
			{
					tok = 39;
			}
//ORIGINAL LINE: case ("="):
			else if (subExp->ToLower() == ("="))
			{
					tok = 40;
			}
//ORIGINAL LINE: case ("<>"):
			else if (subExp->ToLower() == ("<>"))
			{
					tok = 41;
			}
//ORIGINAL LINE: case ("and"):
			else if (subExp->ToLower() == ("and"))
			{
					tok = 42;
			}
//ORIGINAL LINE: case ("or"):
			else if (subExp->ToLower() == ("or"))
			{
					tok = 43;
			}
//ORIGINAL LINE: case ("not"):
			else if (subExp->ToLower() == ("not"))
			{
					tok = 44;
			}
//ORIGINAL LINE: case ("xor"):
			else if (subExp->ToLower() == ("xor"))
			{
					tok = 45;
			}
//ORIGINAL LINE: case ("nand"):
			else if (subExp->ToLower() == ("nand"))
			{
					tok = 72;
			}
//ORIGINAL LINE: case ("nor"):
			else if (subExp->ToLower() == ("nor"))
			{
					tok = 73;
			}
//ORIGINAL LINE: case ("nxor"):
			else if (subExp->ToLower() == ("nxor"))
			{
					tok = 74;
			}
//ORIGINAL LINE: case ("erf("):
			else if (subExp->ToLower() == ("erf("))
			{
					tok = 46;
			}
//ORIGINAL LINE: case ("gamma("):
			else if (subExp->ToLower() == ("gamma("))
			{
					tok = 47;
			}
//ORIGINAL LINE: case ("gammaln("):
			else if (subExp->ToLower() == ("gammaln("))
			{
					tok = 48;
			}
//ORIGINAL LINE: case ("digamma("):
			else if (subExp->ToLower() == ("digamma("))
			{
					tok = 49;
			}
//ORIGINAL LINE: case ("beta("):
			else if (subExp->ToLower() == ("beta("))
			{
					tok = 50;
			}
//ORIGINAL LINE: case ("zeta("):
			else if (subExp->ToLower() == ("zeta("))
			{
					tok = 51;
			}
//ORIGINAL LINE: case ("ei("):
			else if (subExp->ToLower() == ("ei("))
			{
					tok = 52;
			}
//ORIGINAL LINE: case ("csc("):
			else if (subExp->ToLower() == ("csc("))
			{
					tok = 53;
			}
//ORIGINAL LINE: case ("sec("):
			else if (subExp->ToLower() == ("sec("))
			{
					tok = 54;
			}
//ORIGINAL LINE: case ("cot("):
			else if (subExp->ToLower() == ("cot("))
			{
					tok = 55;
			}
//ORIGINAL LINE: case ("acsc("):
			else if (subExp->ToLower() == ("acsc("))
			{
					tok = 56;
			}
//ORIGINAL LINE: case ("asec("):
			else if (subExp->ToLower() == ("asec("))
			{
					tok = 57;
			}
//ORIGINAL LINE: case ("acot("):
			else if (subExp->ToLower() == ("acot("))
			{
					tok = 58;
			}
//ORIGINAL LINE: case ("csch("):
			else if (subExp->ToLower() == ("csch("))
			{
					tok = 59;
			}
//ORIGINAL LINE: case ("sech("):
			else if (subExp->ToLower() == ("sech("))
			{
					tok = 60;
			}
//ORIGINAL LINE: case ("coth("):
			else if (subExp->ToLower() == ("coth("))
			{
					tok = 61;
			}
//ORIGINAL LINE: case ("acsch("):
			else if (subExp->ToLower() == ("acsch("))
			{
					tok = 62;
			}
//ORIGINAL LINE: case ("asech("):
			else if (subExp->ToLower() == ("asech("))
			{
					tok = 63;
			}
//ORIGINAL LINE: case ("acoth("):
			else if (subExp->ToLower() == ("acoth("))
			{
					tok = 64;
			}
//ORIGINAL LINE: case ("rad("):
			else if (subExp->ToLower() == ("rad("))
			{
					tok = 68;
			}
//ORIGINAL LINE: case ("deg("):
			else if (subExp->ToLower() == ("deg("))
			{
					tok = 69;
			}
//ORIGINAL LINE: case ("grad("):
			else if (subExp->ToLower() == ("grad("))
			{
					tok = 71;
			}
//ORIGINAL LINE: case ("round("):
			else if (subExp->ToLower() == ("round("))
			{
					tok = 70;

			}
			else
			{
					tok = -1;
			}
			return tok;
		}

		double AttributeCalculator::EvaluateFunction(int index, double a, double b)
		{
			constexpr double cvAngleCoeff = 1.0; //This has to assign proper value accoding to the unit as Radiaous or Degree.
			double result;
			switch (index)
			{
				case (0):
					result = a + b;
					break;
				case 1:
					result = a - b;
					break;
				case 2:
					result = a * b;
					break;
				case 3:
					result = a / b;
					break;
				case 4:
					result = a * (b / 100);
					break;
				case 5:
					result = Math::Floor(a / b);
					break;
				case 6:
					result = Math::Pow(a, b);
					break;
				case 7:
					result = Math::Abs(a);
					break;
				case 8:
					result = Math::Atan(a) / cvAngleCoeff;
					break;
				case 9:
					result = Math::Cos(a * cvAngleCoeff);
					break;
				case 10:
					result = Math::Sin(a * cvAngleCoeff);
					break;
				case 11:
					result = Math::Exp(a);
					break;
				case 13:
					result = Math::Floor(a);
					break;
				case 14:
					result = Math::Floor(a);
					break;
				case 67:
					result = a - Math::Floor(a);
					break;
				case 15:
					result = Math::Log(a, Math::E);
					break;
				case 16:
					result = Math::Log10(a);
					break;
				//case 17: result = Math.r //return a random number of  type single 
				//break;
				case 18:
					result = Math::Sign(a);
					break;
				case 19:
					result = Math::Sqrt(a);
					break;
				case 65:
					result = Math::Sign(a) * Math::Pow(Math::Abs(a), (1 / 3.0));
					break;
				case 20:
					result = Math::Tan(a * cvAngleCoeff);
					break;
				case 21:
					result = Math::Acos(a) / cvAngleCoeff;
					break;
				case 22:
					result = Math::Asin(a) / cvAngleCoeff;
					break;
				case 23:
					result = Math::Cosh(a);
					break;
				case 24:
					result = Math::Sinh(a);
					break;
				case 25:
					result = Math::Tanh(a);
					break;
				case 26:
					result = Math::Log(a + Math::Sqrt(a * a - 1)); // what?
					break;
				case 27:
					result = Math::Log(a + Math::Sqrt(a * a + 1));
					break;
				case 28:
					result = Math::Log((1 + a) / (1 - a) / 2);
					break;

				case 66:
				{
						if (a > 0)
						{
							result = Math::Pow(a, (1 / b));
						}
						else
						{
							//if(Math.IEEERemainder(b,2)!=0)
							if ((b % 2) != 0)
							{
								result = Math::Pow(a, (1 / b));
							}
							else
							{
								throw gcnew Exception(MessageStrings::RootNthRootIncorrect);
							}
						}
				}
					break;
				case 29:
					result = a % b; //Math.IEEERemainder(a,b); //check no
					break;
				case 30:
					result = Fact(a);
					break;
				case 31:
					result = Comb(a, b);
					break;
				case 32:
					result = Math::Min(a, b);
					break;
				case 33:
					result = Math::Max(a, b);
					break;
				case 34:
					result = MCD(a, b);
					break;
				case 35:
					result = Mcm(a, b);
					break;
				case 36:
				{
						if (a > b)
						{
							result = 1.0;
						}
						else
						{
							result = 0.0;
						}
				}
					break;
				case 37:
				{
						if (a >= b)
						{
							result = 1.0;
						}
						else
						{
							result = 0.0;
						}
				}
					break;
				case 38:
				{
						if (a < b)
						{
							result = 1.0;
						}
						else
						{
							result = 0.0;
						}
				}
					break;
				case 39:
				{
						if (a <= b)
						{
							result = 1.0;
						}
						else
						{
							result = 0.0;
						}
				}
					break;
				case 40:
				{
						if (a == b)
						{
							result = 1.0;
						}
						else
						{
							result = 0.0;
						}
				}
					break;
				case 41:
				{
						if (a != b)
						{
							result = 1.0;
						}
						else
						{
							result = 0.0;
						}
				}
					break;
				case 42:
				{
						if ((a != 0) && (b != 0))
						{
							result = 1.0;
						}
						else
						{
							result = 0.0;
						}
				}
					break;
				case 43:
				{
						if ((a != 0) || (b != 0))
						{
							result = 1.0;
						}
						else
						{
							result = 0.0;
						}
				}
					break;
				case 44:
				{
						if (a == 0)
						{
							result = 1.0;
						}
						else
						{
							result = 0.0;
						}
				}
					break;
				case 45:
				{
						if ((a != 0) != (b != 0))
						{
							result = 1.0;
						}
						else
						{
							result = 0.0;
						}
				}
					break;
				case 72:
				{
						if ((a == 0) || (b == 0))
						{
							result = 1.0;
						}
						else
						{
							result = 0.0;
						}
				}
					break;
				case 73:
				{
						if ((a == 0) && (b == 0))
						{
							result = 1.0;
						}
						else
						{
							result = 0.0;
						}
				}
					break;
				case 74:
				{
						if ((a != 0) == (b != 0))
						{
							result = 1.0;
						}
						else
						{
							result = 0.0;
						}
				}
					break;
				case 46:
					result = Erf(a);
					break;
				case 47:
					result = Gamma();
					break;
				case 48:
					result = GammaLn();
					break;
				case 49:
					result = Digamma(a);
					break;
				case 50:
					result = Beta(a, b);
					break;
				case 51:
					result = Zeta(a);
					break;
				case 52:
					result = ExpIntegr(a);
					break;
				case 53:
					result = (1 / Math::Sin(a * cvAngleCoeff));
					break;
				case 54:
					result = (1 / Math::Cos(a * cvAngleCoeff));
					break;
				case 55:
					result = (1 / Math::Tan(a * cvAngleCoeff));
					break;
				case 56:
					result = AsinFunction(a);
					break;
				case 57:
					result = AcosFunction(a);
					break;
				case 58:
					result = (Math::PI / (2 - Math::Atan(a)) / cvAngleCoeff);
					break;
				case 59:
					result = 1 / ((Math::Exp(a) - Math::Exp(-a)) / 2);
					break;
				case 60:
					result = 1 / ((Math::Exp(a) + Math::Exp(-a)) / 2);
					break;
				case 61:
					result = 1 / ((Math::Exp(a) - Math::Exp(-a)) / (Math::Exp(a) + Math::Exp(-a)));
					break;
				case 62:
					result = Math::Log(1 / a + Math::Sqrt(1 / a * 1 / a + 1), E);
					break;
				case 63:
					result = Math::Log(1 / a + Math::Sqrt(1 / a * 1 / a - 1), E);
					break;
				case 64:
					result = Math::Log((1 + 1 / a) / (1 - 1 / a), E) / 2;
					break;
				case 68:
					result = a / cvAngleCoeff;
					break;
				case 69:
					result = a / cvAngleCoeff * Math::PI / 180;
					break;
				case 71:
					result = a / cvAngleCoeff * Math::PI / 200;
					break;
				case 70:
					result = RoundFunction(a, b);
					break;
				default:
					throw gcnew Exception(MessageStrings::NonStandardFunction);
			}

			return result;
		}

		double AttributeCalculator::RoundFunction(double x, double d)
		{
			double b = Math::Pow(10, d);
			x = x * b;
			double xi = Convert::ToInt32(Math::Floor(x));
			double xd = x - xi;
			if (xd > 0.5)
			{
				xi++;
			}
			return (xi / b);
		}

		double AttributeCalculator::AcosFunction(double a)
		{
			if (a == 1)
			{
				return 0;
			}
			return a == -1 ? Math::PI : Math::Atan(-a / Math::Sqrt(-a * a + 1)) + 2 * Math::Atan(1);
		}

		double AttributeCalculator::AsinFunction(double a)
		{
			if (Math::Abs(a) == 1)
			{
				return (Math::Sign(a) * Math::PI / 2);
			}
			return (Math::Atan(a / Math::Sqrt(-a * a + 1)));
		}

		double AttributeCalculator::ExpIntegr(double x)
		{
			constexpr double eps = 0.000000000000001;
			constexpr double euler = 0.577215664901532;
			constexpr int maxit = 100;
			constexpr double fpmin = 1E-30;
			if (x <= 0)
			{
				return 0;
			}
			if (x < fpmin) //Special case: avoid failure of convergence test be-
			{
				return (Math::Log(x, E) + euler); //'cause of under ow.
			}
			double sum;
			double term;
			if (x <= -Math::Log(eps, E))
			{
				sum = 0;
				double fact = 1;
				for (int k = 1; k < maxit + k; k++)
				{
					fact = fact * x / k;
					term = fact / k;
					sum += term;
					if (term < eps * sum)
					{
						break;
					}
				}
				return (Math::Log(eps, E)); //cause of under ow.
			}
			sum = 0; //Start with second term.
			term = 1;
			for (int k = 1; k < maxit + 1; k++)
			{
				double prev = term;
				term = term * k / x;
				if (term < eps)
				{
					break; //Since al sum is greater than one, term itself ap-
				}
				if (term < prev)
				{
					sum += term; //Still converging: add new term.
				}
				else
				{
					sum -= prev;
					break;
				}
			}
			return (Math::Exp(x) * (1 + sum) / x);
		}

		double AttributeCalculator::Zeta(double x)
		{
			double coeff = 1.0;
			constexpr int nMax = 1000;
			constexpr double tiny = 0.0000000000000001;
			int n = 0;
			double s = 0;
			while (Math::Abs(coeff) < tiny || n > nMax)
			{
				double s1 = 0;
				double cnk = 1;
				for (int k = 0; k < n + 1; k++)
				{
					if (k > 0)
					{
						cnk = cnk * (n - k + 1) / k;
					}
					s1 = s1 + Math::Pow(-1, k) * cnk / Math::Pow(k + 1, x);
				}
				coeff = s1 / Math::Pow(2, 1 + n);
				s += coeff;
				n++;
			}
			return (s / (1 - Math::Pow(2, 1 - x)));
		}

		double AttributeCalculator::Beta(double z, double w)
		{
			return (Math::Exp(GammaLn() + GammaLn() - GammaLn()));
		}

		double AttributeCalculator::Fact(double n)
		{
			if (n < 0)
			{
				throw gcnew ArgumentException(MessageStrings::FactGreaterThanZero);
			}
			if (n == 1.0 || n == 0.0)
			{
				return 1.0;
			}
			double res = 1.0;
			for (int i = 0; i < Math::Floor(n); i++)
			{
				res = res * (i + 1);
			}
			return res;
		}

		Double AttributeCalculator::Comb(double a, double b)
		{
			double y = 0.0;
			int n = Convert::ToInt32(a);
			int k = Convert::ToInt32(b);
			if (n < 0)
			{
				return 0.0;
			}
			if (k < 1 || k > n)
			{
				k = 0;
			}
			if (n == 0 || k == 0 || k == n)
			{
				return 1.0;
			}
			if (k > Convert::ToInt32(n / 2))
			{
				k = n - k;
			}
			for (int i = 2; i < k + 1; i++)
			{
				y = y * (n + 1 - i) / i;
			}
			return y;
		}

		double AttributeCalculator::MCD(double a, double b)
		{
			double y = a;
			double x = b;
			while (x > 0)
			{
				double r = y % x;
				y = x;
				x = r;
			}
			return y;
		}

		double AttributeCalculator::Mcm(double a, double b)
		{
			return (a * b / MCD(a, b));
		}

		double AttributeCalculator::Erf(double x)
		{
			constexpr int maxloop = 400;
			constexpr double tiny = 0.000000000000001;
			double y;
			double f2 = 0.0;
			if (x <= 2)
			{
				double t = 2 * x * x;
				double p = 1;
				double s = 1;
				for (int i = 3; i < maxloop; i = i + 2)
				{
					p = p * t / i;
					s = s + p;
					if (p < tiny)
					{
						break;
					}
				}
				y = 2 * s * x * Math::Exp(-x * x) / Math::Sqrt(Math::PI);
			}
			else
			{
				double a0 = 1;
				double b0 = 0;
				double a1 = 0;
				double b1 = 1;
				double f1 = 0;
				for (int i = 1; i < maxloop; i++)
				{
					double g = 2 - (i % 2);
					double a2 = g * x * a1 + i * a0;
					double b2 = g * x * b1 + i * b0;
					f2 = a2 / b2;
					double d = Math::Abs(f2 - f1);
					if (d < tiny)
					{
						break;
					}
					a0 = a1;
					b0 = b1;
					a1 = a2;
					b1 = b2;
					f1 = f2;
				}
				y = 1 - 2 * Math::Exp(-x * x) / (2 * x + f2) / Math::Sqrt(Math::PI);
			}
			return y;
		}

		double AttributeCalculator::Gamma()
		{
			double mantissa = 0.0;
			int expo = 0;
			GammaSplit(mantissa, expo);
			return (mantissa * Math::Pow(10, expo));

		}

		double AttributeCalculator::GammaLn()
		{
			double mantissa = 0.0;
			int expo = 0;
			GammaSplit(mantissa, expo);
			return (Math::Log(mantissa, E) + expo * Math::Log(10, E));
		}

		double AttributeCalculator::Digamma(double x)
		{
			array<double> ^b1 = gcnew array<double>(12);
			array<double> ^b2 = gcnew array<double>(12);
			double z;
			//int k;
			constexpr short limLow = 8;
			//Bernoulli's numbers
			b1[0] = 1;
			b2[0] = 1;
			b1[1] = 1;
			b2[1] = 6;
			b1[2] = -1;
			b2[2] = 30;
			b1[3] = 1;
			b2[3] = 42;
			b1[4] = -1;
			b2[4] = 30;
			b1[5] = 5;
			b2[5] = 66;
			b1[6] = -691;
			b2[6] = 2730;
			b1[7] = 7;
			b2[7] = 6;
			b1[8] = -3617;
			b2[8] = 360;
			b1[9] = 43867;
			b2[9] = 798;
			b1[10] = -174611;
			b2[10] = 330;
			b1[11] = 854513;
			b2[11] = 138;
			if (x < limLow)
			{
				z = x - 1 + limLow;
			}
			else
			{
				z = x + 1;
			}
			double s = 0;
			for (int k = 1; k < 12; k++)
			{
				double tem = b1[k] / b2[k] / k / Math::Pow(z, (2 * k));
				s += tem;
			}
			double y = Math::Log(z, E) + 0.5 * (1 / (z - s));
			if (x <= limLow)
			{
				s = 0;
				for (int k = 0; k < limLow; k++)
				{
					s = (s + 1) / (x + k);
				}
				y -= s;
			}
			return y;
		}

		void AttributeCalculator::GammaSplit(double %mantissa, int %expo)
		{
			constexpr double z = 0.0;
			array<double> ^cf = gcnew array<double>(15);
			constexpr double doublepi = 6.28318530717959;
			constexpr double g = 4.7421875;
			cf[0] = 0.999999999999997;
			cf[1] = 57.1562356658629;
			cf[2] = -59.5979603554755;
			cf[3] = 14.1360979747417;
			cf[4] = -0.49191381609762;
			cf[5] = 0.0000339946499848119;
			cf[6] = 0.0000465236289270486;
			cf[7] = -0.0000983744753048796;
			cf[8] = 0.000158088703224912;
			cf[9] = -0.000210264441724105;
			cf[10] = 0.000217439618115213;
			cf[11] = -0.000164318106536764;
			cf[12] = 0.0000844182239838528;
			cf[13] = -0.0000261908384015814;
			cf[14] = 0.00000368991826595316;

			double w = Math::Exp(g) / Math::Sqrt(doublepi);
			double s = cf[0];
			for (int i = 1; i < 15; i++)
			{
				s += cf[i] / (z + 1);
			}
			s /= w;
			double p = Math::Log((z + g + 0.5) / Math::Exp(1), E) * (z + 0.5) / Math::Log(10, E);
			//split in mantissa and exponent to avoid overflow
			expo = Convert::ToInt32(Math::Floor(p));
			p -= expo;
			mantissa = Math::Pow(10, p) * s;
			//rescaling
			p = Math::Floor(Math::Log(mantissa, E) / Math::Log(10, E));
			mantissa = mantissa * (Math::Pow(10, -p));
			expo += Convert::ToInt32(p);

		}

		bool AttributeCalculator::CheckExpo(String ^arg)
		{
			// char[] number = new char[10] { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9' };
			bool exponentioal = false;
			String ^eguTrim = arg->Trim();
			if (arg->Length < 2)
			{
				return false;
			}
			if ((eguTrim->IndexOf("E", 0, 1) == 0) || (eguTrim->IndexOf("e", 0, 1) == 0))
			{
				//check the next character
				//if ((eguTrim.IndexOf("+", 1, 1) == 1) || (eguTrim.IndexOf("-", 1, 1) == 1) || (eguTrim.IndexOfAny(number, 1) == 1))
				//{
				exponentioal = true;
				//eguTrim.Remove(0, 1);
				//}
			}
			return exponentioal;
		}

		double AttributeCalculator::ConvSymbConst(String ^arg)
		{
			double val;
//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//			switch (arg)
//ORIGINAL LINE: case ("PI"):
			if (arg == ("PI") || arg == ("pi"))
			{
					val = Math::PI; //pi-greek
			}
//ORIGINAL LINE: case ("PI2"):
			else if (arg == ("PI2") || arg == ("pi2"))
			{
					val = Math::PI / 2; //pi-greek/2
			}
//ORIGINAL LINE: case ("PI3"):
			else if (arg == ("PI3") || arg == ("pi3"))
			{
					val = Math::PI / 3; //pi-greek/3
			}
//ORIGINAL LINE: case ("PI4"):
			else if (arg == ("PI4") || arg == ("pi4"))
			{
					val = Math::PI / 4; //pi-greek/4
			}
//ORIGINAL LINE: case ("e"):
			else if (arg == ("e"))
			{
					val = 2.71828182845905; //Euler-Napier
			}
//ORIGINAL LINE: case ("eu"):
			else if (arg == ("eu"))
			{
					val = 0.577215664901533; //Euler-Mascheroni
			}
//ORIGINAL LINE: case ("phi"):
			else if (arg == ("phi"))
			{
					val = 1.61803398874989; //golden ratio
			}
//ORIGINAL LINE: case ("g"):
			else if (arg == ("g"))
			{
					val = 9.80665; //Acceleration due to gravity
			}
//ORIGINAL LINE: case ("G"):
			else if (arg == ("G"))
			{
					val = 6.672 * Math::Pow(10, -11); //Gravitational constant
			}
//ORIGINAL LINE: case ("R"):
			else if (arg == ("R"))
			{
					val = 8.31451; //Gas constant
			}
//ORIGINAL LINE: case ("eps"):
			else if (arg == ("eps"))
			{
					val = 8.854187817 * Math::Pow(10, -12); //Permittivity of vacuum
			}
//ORIGINAL LINE: case ("mu"):
			else if (arg == ("mu"))
			{
					val = 12.566370614 * Math::Pow(10, -7); //Permeability of vacuum
			}
//ORIGINAL LINE: case ("c"):
			else if (arg == ("c"))
			{
					val = 2.99792458 * Math::Pow(10, 8); //Speed of light
			}
//ORIGINAL LINE: case ("q"):
			else if (arg == ("q"))
			{
					val = 1.60217733 * Math::Pow(10, -19); //Elementary charge
			}
//ORIGINAL LINE: case ("me"):
			else if (arg == ("me"))
			{
					val = 9.1093897 * Math::Pow(10, -31); //Electron rest mass
			}
//ORIGINAL LINE: case ("mp"):
			else if (arg == ("mp"))
			{
					val = 1.6726231 * Math::Pow(10, -27); //Proton rest mass
			}
//ORIGINAL LINE: case ("K"):
			else if (arg == ("K"))
			{
					val = 1.380658 * Math::Pow(10, -23); //Boltzmann constant
			}
//ORIGINAL LINE: case ("h"):
			else if (arg == ("h"))
			{
					val = 6.6260755 * Math::Pow(10, -34); //Planck constant
			}
			else
			{
					return -1.0;
			}
			return val;

		}

		double AttributeCalculator::ConvEgu(String ^arg)
		{
			bool exponentioal = false;
			String ^eguNumber = nullptr;
			double factor = 1.0;

			String ^eguTrim = arg->Trim();
			array<Char> ^number = gcnew array<Char> {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};
			for (int i = 0; i < eguTrim->Length; i++)
			{
				//Check IS it exponential value
				if ((eguTrim->IndexOf("E", 0, 1) == 0) || (eguTrim->IndexOf("e", 0, 1) == 0))
				{
					//check the next character
					if ((eguTrim->IndexOf("+", 1, 1) == 1) || (eguTrim->IndexOf("-", 1, 1) == 1) || (eguTrim->IndexOfAny(number, 1) == 1))
					{
						exponentioal = true;
						eguTrim->Remove(0, 1);
					}
				}

				//chech the decimal point in the number
				if ((eguTrim->IndexOf(".", 0, 1) == 0) || (eguTrim->IndexOf("+", 0, 1) == 0) || (eguTrim->IndexOf("-", 0, 1) == 0))
				{
					eguNumber += eguTrim->Substring(0, 1);
					eguTrim->Remove(0, 1);
					continue;
				}
				//check the number
				if (eguTrim->IndexOfAny(number, 0) == 0)
				{
					eguNumber += eguTrim->Substring(0, 1);
					eguTrim->Remove(0, 1);
					continue;
				}
				if (eguTrim->Length <= 0)
				{
					continue;
				}
				String ^eguStr = eguTrim->Substring(0, 1);
//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//				switch (eguStr)
//ORIGINAL LINE: case ("p"):
				if (eguStr == ("p"))
				{
						factor = Math::Pow(10, -12);
				}
//ORIGINAL LINE: case ("n"):
				else if (eguStr == ("n"))
				{
						factor = Math::Pow(10, -9);
				}
//ORIGINAL LINE: case ("µ"):
				else if (eguStr == ("µ") || eguStr == ("u"))
				{
						factor = Math::Pow(10, -6);
				}
//ORIGINAL LINE: case ("m"):
				else if (eguStr == ("m"))
				{
						factor = Math::Pow(10, -3);
				}
//ORIGINAL LINE: case ("c"):
				else if (eguStr == ("c"))
				{
						factor = Math::Pow(10, -2);
				}
//ORIGINAL LINE: case ("k"):
				else if (eguStr == ("k"))
				{
						factor = Math::Pow(10, 3);
				}
//ORIGINAL LINE: case ("M"):
				else if (eguStr == ("M"))
				{
						factor = Math::Pow(10, 6);
				}
//ORIGINAL LINE: case ("G"):
				else if (eguStr == ("G"))
				{
						factor = Math::Pow(10, 9);
				}
//ORIGINAL LINE: case ("T"):
				else if (eguStr == ("T"))
				{
						factor = Math::Pow(10, 12);
				}
				else
				{
						factor = 1.0;
				}

				if (factor == 1.0)
				{
					eguStr = eguTrim->Substring(0);
//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//					switch (eguStr)
//ORIGINAL LINE: case ("s"):
					if (eguStr == ("s") || eguStr == ("Hz") || eguStr == ("m") || eguStr == ("rad") || eguStr == ("Rad") || eguStr == ("RAD") || eguStr == ("S") || eguStr == ("V") || eguStr == ("A") || eguStr == ("W") || eguStr == ("F") || eguStr == ("bar") || eguStr == ("Pa") || eguStr == ("Nm") || eguStr == ("Ohm") || eguStr == ("ohm")) //second
					{
							factor = 1.0;
					}
//ORIGINAL LINE: case ("g"):
					else if (eguStr == ("g"))
					{
							factor = 0.001; //gramme
					}
					else
					{
							factor = 1.0;
					}
				}
				else
				{
					eguStr = eguTrim->Substring(1);
//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//					switch (eguStr)
//ORIGINAL LINE: case ("s"):
					if (eguStr == ("s") || eguStr == ("Hz") || eguStr == ("m") || eguStr == ("rad") || eguStr == ("Rad") || eguStr == ("RAD") || eguStr == ("S") || eguStr == ("V") || eguStr == ("A") || eguStr == ("W") || eguStr == ("F") || eguStr == ("bar") || eguStr == ("Pa") || eguStr == ("Nm") || eguStr == ("Ohm") || eguStr == ("ohm")) //second
					{
							factor = factor * 1.0;
					}
//ORIGINAL LINE: case ("g"):
					else if (eguStr == ("g"))
					{
							factor = factor * 0.001; //gramme
					}
					else
					{
							factor = 1.0;
					}
				}
			}
			if (eguNumber == nullptr)
			{
				if (factor == 1.0)
				{
					return -1.0;
				}
				return factor;
			}
			if (exponentioal == false)
			{
				return (Convert::ToDouble(eguNumber) * factor);
			}
			return (Math::Exp(Convert::ToDouble(eguNumber)) * factor);
		}

		bool AttributeCalculator::IsNumeric(String ^arg)
		{
			if (arg == nullptr)
			{
				return false;
			}
			array<Char> ^number = gcnew array<Char> {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '.'};
			if (arg->IndexOfAny(number, 0) == 0)
			{
				return true;
			}
			else
			{
				return false;
			}
		}

		double AttributeCalculator::CvDegree(String ^arg)
		{
			//Not implement yet
			return 0.0;

		}

		void AttributeCalculator::linkLabel1_LinkClicked(Object ^sender, LinkLabelLinkClickedEventArgs ^e)
		{
			CalculatorUserGuide ^calUseGui = gcnew CalculatorUserGuide();
			calUseGui->ShowDialog();
		}

		void AttributeCalculator::lstViewFields_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{

		}

		void AttributeCalculator::lstBoxFunctions_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{

		}

		void AttributeCalculator::btnPlus_Click(Object ^sender, EventArgs ^e)
		{
			String ^temp = " + ";
			Expression = rtxtComputaion->Text;
			Expression = Expression + temp;
			DisplyExpression();

		}

		void AttributeCalculator::btnMinus_Click(Object ^sender, EventArgs ^e)
		{
			String ^temp = " - ";
			Expression = rtxtComputaion->Text;
			Expression = Expression + temp;
			DisplyExpression();
		}

		void AttributeCalculator::btnMultiply_Click(Object ^sender, EventArgs ^e)
		{
			String ^temp = " * ";
			Expression = rtxtComputaion->Text;
			Expression = Expression + temp;
			DisplyExpression();
		}

		void AttributeCalculator::btnDivide_Click(Object ^sender, EventArgs ^e)
		{
			String ^temp = " / ";
			Expression = rtxtComputaion->Text;
			Expression = Expression + temp;
			DisplyExpression();
		}

		void AttributeCalculator::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void AttributeCalculator::InitializeComponent()
		{
			System::ComponentModel::ComponentResourceManager ^resources = gcnew System::ComponentModel::ComponentResourceManager(AttributeCalculator::typeid);
			this->lblFieldTitle = gcnew System::Windows::Forms::Label();
			this->lstViewFields = gcnew System::Windows::Forms::ListView();
			this->lstBoxFunctions = gcnew System::Windows::Forms::ListBox();
			this->lblFunctions = gcnew System::Windows::Forms::Label();
			this->btnClaculate = gcnew System::Windows::Forms::Button();
			this->btnClose = gcnew System::Windows::Forms::Button();
			this->btnPlus = gcnew System::Windows::Forms::Button();
			this->btnDivide = gcnew System::Windows::Forms::Button();
			this->btnMultiply = gcnew System::Windows::Forms::Button();
			this->btnMinus = gcnew System::Windows::Forms::Button();
			this->lblDestinationFieldTitle = gcnew System::Windows::Forms::Label();
			this->comDestFieldComboBox = gcnew System::Windows::Forms::ComboBox();
			this->lblAssignment = gcnew System::Windows::Forms::Label();
			this->rtxtComputaion = gcnew System::Windows::Forms::RichTextBox();
			this->linkLabel1 = gcnew System::Windows::Forms::LinkLabel();
			this->lblComputaion = gcnew System::Windows::Forms::Label();
			this->SuspendLayout();
			// 
			// lblFieldTitle
			// 
			this->lblFieldTitle->AutoSize = true;
			this->lblFieldTitle->Location = System::Drawing::Point(15, 12);
			this->lblFieldTitle->Name = "lblFieldTitle";
			this->lblFieldTitle->Size = System::Drawing::Size(129, 13);
			this->lblFieldTitle->TabIndex = 0;
			this->lblFieldTitle->Text = "Table Fields: Double click";
			// 
			// lstViewFields
			// 
			this->lstViewFields->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 9.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->lstViewFields->FullRowSelect = true;
			this->lstViewFields->Location = System::Drawing::Point(18, 35);
			this->lstViewFields->Name = "lstViewFields";
			this->lstViewFields->ShowItemToolTips = true;
			this->lstViewFields->Size = System::Drawing::Size(247, 149);
			this->lstViewFields->TabIndex = 1;
			this->lstViewFields->TileSize = System::Drawing::Size(247, 30);
			this->lstViewFields->UseCompatibleStateImageBehavior = false;
			this->lstViewFields->View = System::Windows::Forms::View::SmallIcon;
			this->lstViewFields->SelectedIndexChanged += gcnew System::EventHandler(this, &AttributeCalculator::lstViewFields_SelectedIndexChanged);
			this->lstViewFields->DoubleClick += gcnew System::EventHandler(this, &AttributeCalculator::lstViewFields_DoubleClick);
			// 
			// lstBoxFunctions
			// 
			this->lstBoxFunctions->FormattingEnabled = true;
			this->lstBoxFunctions->Items->AddRange(gcnew array<System::Object^>(75) {"+", "-", "*", "/", "%", "^", "!", "abs( x )", "atan( x )", "cos( x )", "sin( x )", "exp( x )", "fix( x )", "int( x )", "dec( x )", "ln( x )", "log( x )", "rnd( x )", "sgn( x )", "Sin( x )", "sqr( x )", "cbr( x )", "tan( x )", "acos( x )", "asin( x )", "cosh( x )", "sinh( x )", "tanh( x )", "acosh( x )", "asinh( x )", "atanh( x )", "root( x,n )", "mod( a,b )", "fact( x )", "comb( n,k )", "min( a,b )", "max( a,b )", "mcd( a,b )", "mcm( a,b )", "gcd( a,b )", "lcm( a,b )", "csc( x )", "sec( x )", "cot( x )", "acsc( x )", "asec( x )", "acot( x )", "csch( x )", "sech( x )", "coth( x )", "acsch( x )", "asech( x )", "acoth( x )", "rad( x )", "deg( x )", "grad( x )", "round( x,d )", " > ", " >= ", " <  ", " <= ", " = ", " <>  ", " and ", " or ", " not ", " xor ", " nand ", " nor ", " nxor ", " Erf( x )", "gamma( x )", "gammaln( x )", "zeta( x )", "Beta( a,b "});
			this->lstBoxFunctions->Location = System::Drawing::Point(305, 35);
			this->lstBoxFunctions->Name = "lstBoxFunctions";
			this->lstBoxFunctions->Size = System::Drawing::Size(130, 147);
			this->lstBoxFunctions->TabIndex = 2;
			this->lstBoxFunctions->SelectedIndexChanged += gcnew System::EventHandler(this, &AttributeCalculator::lstBoxFunctions_SelectedIndexChanged);
			this->lstBoxFunctions->DoubleClick += gcnew System::EventHandler(this, &AttributeCalculator::lstBoxFunctions_DoubleClick);
			// 
			// lblFunctions
			// 
			this->lblFunctions->AutoSize = true;
			this->lblFunctions->Location = System::Drawing::Point(302, 12);
			this->lblFunctions->Name = "lblFunctions";
			this->lblFunctions->Size = System::Drawing::Size(118, 13);
			this->lblFunctions->TabIndex = 3;
			this->lblFunctions->Text = "Functions: Double click";
			// 
			// btnClaculate
			// 
			this->btnClaculate->Location = System::Drawing::Point(369, 332);
			this->btnClaculate->Name = "btnClaculate";
			this->btnClaculate->Size = System::Drawing::Size(77, 24);
			this->btnClaculate->TabIndex = 5;
			this->btnClaculate->Text = "Calculate";
			this->btnClaculate->UseVisualStyleBackColor = true;
			this->btnClaculate->Click += gcnew System::EventHandler(this, &AttributeCalculator::btnClaculate_Click);
			// 
			// btnClose
			// 
			this->btnClose->Location = System::Drawing::Point(369, 379);
			this->btnClose->Name = "btnClose";
			this->btnClose->Size = System::Drawing::Size(77, 24);
			this->btnClose->TabIndex = 6;
			this->btnClose->Text = "Close";
			this->btnClose->UseVisualStyleBackColor = true;
			this->btnClose->Click += gcnew System::EventHandler(this, &AttributeCalculator::btnClose_Click);
			// 
			// btnPlus
			// 
			this->btnPlus->Location = System::Drawing::Point(305, 188);
			this->btnPlus->Name = "btnPlus";
			this->btnPlus->Size = System::Drawing::Size(26, 21);
			this->btnPlus->TabIndex = 7;
			this->btnPlus->Text = "+";
			this->btnPlus->UseVisualStyleBackColor = true;
			this->btnPlus->Click += gcnew System::EventHandler(this, &AttributeCalculator::btnPlus_Click);
			// 
			// btnDivide
			// 
			this->btnDivide->Location = System::Drawing::Point(401, 188);
			this->btnDivide->Name = "btnDivide";
			this->btnDivide->Size = System::Drawing::Size(26, 21);
			this->btnDivide->TabIndex = 9;
			this->btnDivide->Text = "/";
			this->btnDivide->UseVisualStyleBackColor = true;
			this->btnDivide->Click += gcnew System::EventHandler(this, &AttributeCalculator::btnDivide_Click);
			// 
			// btnMultiply
			// 
			this->btnMultiply->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 9.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->btnMultiply->Location = System::Drawing::Point(369, 188);
			this->btnMultiply->Name = "btnMultiply";
			this->btnMultiply->Size = System::Drawing::Size(26, 21);
			this->btnMultiply->TabIndex = 10;
			this->btnMultiply->Text = " * ";
			this->btnMultiply->UseVisualStyleBackColor = true;
			this->btnMultiply->Click += gcnew System::EventHandler(this, &AttributeCalculator::btnMultiply_Click);
			// 
			// btnMinus
			// 
			this->btnMinus->Location = System::Drawing::Point(337, 188);
			this->btnMinus->Name = "btnMinus";
			this->btnMinus->Size = System::Drawing::Size(26, 21);
			this->btnMinus->TabIndex = 11;
			this->btnMinus->Text = "-";
			this->btnMinus->UseVisualStyleBackColor = true;
			this->btnMinus->Click += gcnew System::EventHandler(this, &AttributeCalculator::btnMinus_Click);
			// 
			// lblDestinationFieldTitle
			// 
			this->lblDestinationFieldTitle->AutoSize = true;
			this->lblDestinationFieldTitle->Location = System::Drawing::Point(15, 212);
			this->lblDestinationFieldTitle->Name = "lblDestinationFieldTitle";
			this->lblDestinationFieldTitle->Size = System::Drawing::Size(105, 13);
			this->lblDestinationFieldTitle->TabIndex = 12;
			this->lblDestinationFieldTitle->Text = "DestinationFieldTitle:";
			// 
			// comDestFieldComboBox
			// 
			this->comDestFieldComboBox->FormattingEnabled = true;
			this->comDestFieldComboBox->Location = System::Drawing::Point(18, 228);
			this->comDestFieldComboBox->Name = "comDestFieldComboBox";
			this->comDestFieldComboBox->Size = System::Drawing::Size(244, 21);
			this->comDestFieldComboBox->TabIndex = 13;
			this->comDestFieldComboBox->Text = "New Field";
			// 
			// lblAssignment
			// 
			this->lblAssignment->AutoSize = true;
			this->lblAssignment->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->lblAssignment->Location = System::Drawing::Point(268, 233);
			this->lblAssignment->Name = "lblAssignment";
			this->lblAssignment->Size = System::Drawing::Size(16, 16);
			this->lblAssignment->TabIndex = 14;
			this->lblAssignment->Text = "=";
			// 
			// rtxtComputaion
			// 
			this->rtxtComputaion->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->rtxtComputaion->ForeColor = System::Drawing::SystemColors::Highlight;
			this->rtxtComputaion->Location = System::Drawing::Point(18, 278);
			this->rtxtComputaion->Name = "rtxtComputaion";
			this->rtxtComputaion->Size = System::Drawing::Size(345, 114);
			this->rtxtComputaion->TabIndex = 15;
			this->rtxtComputaion->Text = "";
			// 
			// linkLabel1
			// 
			this->linkLabel1->AutoSize = true;
			this->linkLabel1->Location = System::Drawing::Point(426, 12);
			this->linkLabel1->Name = "linkLabel1";
			this->linkLabel1->Size = System::Drawing::Size(32, 13);
			this->linkLabel1->TabIndex = 16;
			this->linkLabel1->TabStop = true;
			this->linkLabel1->Text = "Help!";
			this->linkLabel1->LinkClicked += gcnew System::Windows::Forms::LinkLabelLinkClickedEventHandler(this, &AttributeCalculator::linkLabel1_LinkClicked);
			// 
			// lblComputaion
			// 
			this->lblComputaion->AutoSize = true;
			this->lblComputaion->Location = System::Drawing::Point(18, 262);
			this->lblComputaion->Name = "lblComputaion";
			this->lblComputaion->Size = System::Drawing::Size(113, 13);
			this->lblComputaion->TabIndex = 17;
			this->lblComputaion->Text = "Computation equation:";
			// 
			// AttributeCalculator
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(459, 415);
			this->Controls->Add(this->lblComputaion);
			this->Controls->Add(this->linkLabel1);
			this->Controls->Add(this->rtxtComputaion);
			this->Controls->Add(this->lblAssignment);
			this->Controls->Add(this->comDestFieldComboBox);
			this->Controls->Add(this->lblDestinationFieldTitle);
			this->Controls->Add(this->btnMinus);
			this->Controls->Add(this->btnMultiply);
			this->Controls->Add(this->btnDivide);
			this->Controls->Add(this->btnPlus);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnClaculate);
			this->Controls->Add(this->lblFunctions);
			this->Controls->Add(this->lstBoxFunctions);
			this->Controls->Add(this->lstViewFields);
			this->Controls->Add(this->lblFieldTitle);
			this->Icon = (safe_cast<System::Drawing::Icon^>(resources->GetObject("$this.Icon")));
			this->Name = "AttributeCalculator";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = "Field Calculator";
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		void AttributeCalculator::lstBoxFunctions_DoubleClick(Object ^sender, System::EventArgs ^e)
		{
			String ^Fun1Full = "Abs( x ) Atn( x ) Cos( x ) Exp( x ) Fix( x ) Int( x ) Ln( x ) Log( x ) Rnd( x ) Sgn( x ) Sin( x ) Sqr( x ) Cbr( x ) Tan( x ) Acos( x ) Asin( x ) " + " Cosh( x ) Sinh( x ) Tanh( x ) Acosh( x ) Asinh( x ) Atanh( x ) Fact( x ) Not( x ) Erf( x ) Gamma( x ) Gammaln( x ) Digamma( x ) Zeta( x ) Ei( x ) " + " csc( x ) sec( x ) cot( x ) acsc( x ) asec( x ) acot( x ) csch( x ) sech( x ) coth( x ) acsch( x ) asech( x ) acoth( x ) Dec( x ) Rad( x ) Deg( x ) Grad( x ) ";
			String ^Fun2Full = "Comb( n,k ) Max( a,b ) Min( a,b ) Mcm( a,b ) Mcd( a,b ) Lcm( a,b ) Gcd( a,b ) Mod( a,b ) Beta( a,b ) Root( x,n ) Round( x,d )";
			String ^temp;

			temp = lstBoxFunctions->SelectedItem->ToString();
			if (Fun1Full->ToLower()->Contains(temp->ToLower())) // check mono variable
			{
				if (temp->Length > 2)
				{
					//temp = "[" + temp +"]";
					temp = " " + temp + " ";
					if (temp != nullptr)
					{
						Expression = rtxtComputaion->Text;
						Expression = Expression + temp;
						//DisplyExpression();
						rtxtComputaion->Focus();
						rtxtComputaion->Text = Expression;
						rtxtComputaion->Select(Expression->Length - 4,1);

					}
				}
			}
			else if (Fun2Full->ToLower()->Contains(temp->ToLower())) // Check di Variable
			{

				if (temp->Length > 4)
				{
					//temp = "[" + temp +"]";
					temp = " " + temp + " ";
					if (temp != nullptr)
					{
						Expression = rtxtComputaion->Text;
						Expression = Expression + temp;
						//DisplyExpression();
						rtxtComputaion->Focus();
						rtxtComputaion->Text = Expression;
						rtxtComputaion->Select(Expression->Length - 6, 1);
					}
				}
			}
			else
			{
				//temp = "[" + temp + "]"; //symbols
				temp = " " + temp + " "; //symbols
				if (temp != nullptr)
				{
					Expression = rtxtComputaion->Text;
					Expression = Expression + temp;
					DisplyExpression();

				}
			}

		}

		void AttributeCalculator::lstViewFields_DoubleClick(Object ^sender, System::EventArgs ^e)
		{
			String ^temp;
			System::Windows::Forms::ListViewItem ^item;
			item = lstViewFields->FocusedItem;
			temp = item->Text;
			temp = temp->Remove(temp->Length - 1, 1);
			temp = "[" + temp + "]";
			if (item != nullptr)
			{
				Expression = rtxtComputaion->Text;
				Expression = Expression + temp;
				DisplyExpression();
			}
		}
	}
}
