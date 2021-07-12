#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 6/18/2009 1:57:10 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Geometries
	{


		/// <summary>
		/// IEnumerableEM
		/// </summary>
		public ref class IEnumerableEM sealed abstract
		{

			/// <summary>
			/// cycles through any strong typed collection where the type implements ICLoneable
			/// and clones each member, inserting that member into the new list.
			/// </summary>
			/// <typeparam name="T"></typeparam>
			/// <param name="original"></param>
			/// <returns></returns>
		public:
			generic<typename T> where T:ICloneable
			static List<T> ^CloneList(IEnumerable<T> ^original);



		};
	}
}
