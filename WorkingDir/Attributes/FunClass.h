#pragma once

#include <string>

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
//
//********************************************************************************************************

namespace MapWindow
{
	namespace Forms
	{
		class FunClass
		{
		private:
			std::wstring _functon;
			int _idx = 0;
			int _priorityLevel = 0;
			std::wstring _preArg;
			std::wstring _nextArg;
			double _value = 0;
			int _posInExpr = 0;
			int _funTok = 0;
			int _noOfArg = 0;

	//		#region constructor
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
			FunClass(const std::wstring &function, int index);

			/// <summary>
			/// Constuction
			/// </summary>
			/// <param name="function">Function name</param>
			/// <param name="index">Index of the class</param>
			/// <param name="posInExp">Position in the expression</param>
			FunClass(const std::wstring &function, int index, int posInExp);

			/// <summary>
			/// Constuction
			/// </summary>
			/// <param name="function">Function name</param>
			/// <param name="index">Index of the class</param>
			/// <param name="posInExp">Position in the expression</param>
			/// <param name="tokVal">Token value</param>
			FunClass(const std::wstring &function, int index, int posInExp, int tokVal);
	//		#endregion

	//		#region Properties

			/// <summary>
			/// Get or Set the Fuction string
			/// </summary>
			void setFunctionName(const std::wstring &value);
			std::wstring getFunctionName() const;

			/// <summary>
			/// Get or Set the Index
			/// </summary>
			void setIndex(int value);
			int getIndex() const;

			/// <summary>
			/// get or set the PriorityLevel
			/// </summary>
			void setPriorityLevel(int value);
			int getPriorityLevel() const;

			/// <summary>
			/// get or set Previous Argument
			/// </summary>
			void setPreviousArgument(const std::wstring &value);
			std::wstring getPreviousArgument() const;

			/// <summary>
			/// get or det the Next argument
			/// </summary>
			void setNextArgument(const std::wstring &value);
			std::wstring getNextArgument() const;

			/// <summary>
			/// get or set the value
			/// </summary>
			void setValue(double value);
			double getValue() const;

			/// <summary>
			/// get or set Position In Expression
			/// </summary>
			void setPositionInExpression(int value);
			int getPositionInExpression() const;

			/// <summary>
			/// set or get token value
			/// </summary>
			void setTokenVal(int value);
			int getTokenVal() const;

			/// <summary>
			/// set or get the no Of arg fuction type
			/// either one or two or more than two 
			/// </summary>
			void setNoOfArg(int value);
			int getNoOfArg() const;

	//		#endregion

	//		#region methode
	//		#endregion
		};
	}
}
