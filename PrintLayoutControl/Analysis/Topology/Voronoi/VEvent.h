#pragma once

#include "Vector2.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { ref class Vector2; } }
namespace MapWindow { namespace Analysis { ref class VDataNode; } }

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from MapWindow.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/27/2009 4:55:32 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
// Name              |   Date             |   Comments
// ------------------|--------------------|---------------------------------------------------------
// Benjamin Dittes   | August 10, 2005    |  Authored original code for working with laser data
// Ted Dunsford      | August 26, 2009    |  Ported and cleaned up the raw source from code project
//********************************************************************************************************

using namespace System;


namespace MapWindow
{
	namespace Analysis
	{


		private ref class VEvent abstract : IComparable
		{
		public:
			virtual property double Y{double get() abstract;}

		protected:
			virtual property double X{double get() abstract;}

			#pragma region IComparable Members

		public:
			virtual int CompareTo(Object ^obj) sealed;

			#pragma endregion
		};

		private ref class VDataEvent : VEvent
		{
		public:
			initonly Vector2 DataPoint;

			VDataEvent(Vector2 dp);

			property double Y
			{
				virtual double get() override;
			}

		protected:
			property double X
			{
				virtual double get() override;
			}

		};

		private ref class VCircleEvent : VEvent
		{
		public:
			VDataNode ^NodeN, ^NodeL, ^NodeR;

			Vector2 Center;

			property double Y
			{
				virtual double get() override;
			}

		protected:
			property double X
			{
				virtual double get() override;
			}

		public:
			bool Valid = true;
		};
	}
}
