#pragma once

using namespace System;

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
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
// The Original Code is TopoGraphicxGIS.dll
//
// The Initial Developer of this Original Code is Kandasamy Prasanna. Created in 09/11/09.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

namespace TopoGraphicxGIS
{
	namespace Forms
	{
		private ref class FunClass
		{
		private:
			String ^_functon;
			int _idx = 0;
			int _priorityLevel = 0;
			String ^_preArg;
			String ^_nextArg;
			double _value = 0;
			int _posInExpr = 0;
			int _funTok = 0;
			int _noOfArg = 0;

			#pragma region constructor
			/// <summary>
			/// Constuction
			/// </summary>
		public:
			FunClass();

			/// <summary>
			/// Constuction
			/// </summary>
			/// <param name="function">Function name</param>
			/// <param name="index">Index of the class</param>
			FunClass(String ^function, int index);

			/// <summary>
			/// Constuction
			/// </summary>
			/// <param name="function">Function name</param>
			/// <param name="index">Index of the class</param>
			/// <param name="posInExp">Position in the expression</param>
			FunClass(String ^function, int index, int posInExp);

			/// <summary>
			/// Constuction
			/// </summary>
			/// <param name="function">Function name</param>
			/// <param name="index">Index of the class</param>
			/// <param name="posInExp">Position in the expression</param>
			/// <param name="tokVal">Token value</param>
			FunClass(String ^function, int index, int posInExp, int tokVal);
			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Get or Set the Fuction string
			/// </summary>
			property String ^FunctionName
			{
				void set(String ^value);
				String ^get();
			}

			/// <summary>
			/// Get or Set the Index
			/// </summary>
			property int Index
			{
				void set(int value);
				int get();
			}

			/// <summary>
			/// get or set the PriorityLevel
			/// </summary>
			property int PriorityLevel
			{
				void set(int value);
				int get();
			}

			/// <summary>
			/// get or set Previous Argument
			/// </summary>
			property String ^PreviousArgument
			{
				void set(String ^value);
				String ^get();
			}

			/// <summary>
			/// get or det the Next argument
			/// </summary>
			property String ^NextArgument
			{
				void set(String ^value);
				String ^get();
			}

			/// <summary>
			/// get or set the value
			/// </summary>
			property double Value
			{
				void set(double value);
				double get();
			}

			/// <summary>
			/// get or set Position In Expression
			/// </summary>
			property int PositionInExpression
			{
				void set(int value);
				int get();
			}

			/// <summary>
			/// set or get token value
			/// </summary>
			property int TokenVal
			{
				void set(int value);
				int get();
			}

			/// <summary>
			/// set or get the no Of arg fuction type
			/// either one or two or more than two 
			/// </summary>
			property int NoOfArg
			{
				void set(int value);
				int get();
			}

			#pragma endregion

			#pragma region methode
			#pragma endregion
		};
	}
}
