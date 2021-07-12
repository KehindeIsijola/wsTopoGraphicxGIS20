#pragma once
#include "AssertionFailedException.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/  Alternately, you can access an earlier version of this content from
// the Net Topology Suite, which is protected by the GNU Lesser Public License
// http://www.gnu.org/licenses/lgpl.html and the sourcecode for the Net Topology Suite
// can be obtained here: http://sourceforge.net/projects/nts.
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from the Net Topology Suite
//
// The Initial Developer to integrate this code into TopoGraphicxGIS 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections;
using namespace System::Text;

namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Utilities
			{
				/// <summary>
				/// A utility for making programming assertions.
				/// </summary>
				public ref class Assert
				{
					/// <summary>
					/// Only static methods!
					/// </summary>
				private:
					Assert();

					/// <summary>
					/// 
					/// </summary>
					/// <param name="assertion"></param>
				public:
					static void IsTrue(bool assertion);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="assertion"></param>
					/// <param name="message"></param>
					static void IsTrue(bool assertion, String ^message);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="expectedValue"></param>
					/// <param name="actualValue"></param>

					static void IsEquals(Object ^expectedValue, Object ^actualValue);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="expectedValue"></param>
					/// <param name="actualValue"></param>
					/// <param name="message"></param>
					static void IsEquals(Object ^expectedValue, Object ^actualValue, String ^message);

					/// <summary>
					/// 
					/// </summary>
					static void ShouldNeverReachHere();

					/// <summary>
					/// 
					/// </summary>
					/// <param name="message"></param>
					static void ShouldNeverReachHere(String ^message);
				};
			}
		}
	}
}
