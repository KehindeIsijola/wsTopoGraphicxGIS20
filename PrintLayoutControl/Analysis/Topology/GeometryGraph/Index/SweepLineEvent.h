#pragma once

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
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
// The Initial Developer to integrate this code into MapWindow 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections;
using namespace System::Text;

namespace MapWindow
{
	namespace GeometriesGraph
	{
		namespace Index
		{
			/// <summary>
			/// 
			/// </summary>
			public ref class SweepLineEvent : IComparable
			{
				/// <summary>
				/// 
				/// </summary>
			public:
				static constexpr int Insert = 1;

				/// <summary>
				/// 
				/// </summary>
				static constexpr int Delete = 2;

			private:
				Object ^edgeSet; // used for red-blue intersection detection
				double xValue = 0;
				int eventType = 0;
				SweepLineEvent ^insertEvent; // null if this is an Insert event
				int deleteEventIndex = 0;
				Object ^obj;

				/// <summary>
				/// 
				/// </summary>
				/// <param name="edgeSet"></param>
				/// <param name="x"></param>
				/// <param name="insertEvent"></param>
				/// <param name="obj"></param>
			public:
				SweepLineEvent(Object ^edgeSet, double x, SweepLineEvent ^insertEvent, Object ^obj);

				/// <summary>
				/// 
				/// </summary>
				property Object ^EdgeSet
				{
					virtual Object ^get();
					virtual void set(Object ^value);
				}

				/// <summary>
				/// 
				/// </summary>
				property bool IsInsert
				{
					virtual bool get();
				}

				/// <summary>
				/// 
				/// </summary>
				property bool IsDelete
				{
					virtual bool get();
				}

				/// <summary>
				/// 
				/// </summary>
				property SweepLineEvent ^InsertEvent
				{
					SweepLineEvent ^get();
				}

				/// <summary>
				/// 
				/// </summary>
				property int DeleteEventIndex
				{
					virtual int get();
					virtual void set(int value);
				}

				/// <summary>
				/// 
				/// </summary>
				property Object ^Object^
				{
					virtual Object ^get();
				}

				/// <summary>
				/// ProjectionEvents are ordered first by their x-value, and then by their eventType.
				/// It is important that Insert events are sorted before Delete events, so that
				/// items whose Insert and Delete events occur at the same x-value will be
				/// correctly handled.
				/// </summary>
				/// <param name="o"></param>
				virtual int CompareTo(Object ^o);
			};
		}
	}
}
