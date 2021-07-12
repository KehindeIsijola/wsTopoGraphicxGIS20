#pragma once

#include "Vector2.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { ref class VDataNode; } }
namespace MapWindow { namespace Analysis { ref class VEdgeNode; } }
namespace MapWindow { namespace Analysis { ref class VDataEvent; } }
namespace MapWindow { namespace Analysis { ref class VoronoiGraph; } }
namespace MapWindow { namespace Analysis { ref class VCircleEvent; } }
namespace MapWindow { namespace Analysis { ref class VoronoiEdge; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/27/2009 4:53:49 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;


namespace MapWindow
{
	namespace Analysis
	{
		private ref class VNode abstract
		{
		private:
			VNode ^_parent;
			VNode ^_left, ^_right;
			property VNode ^Left
			{
				VNode ^get();
				void set(VNode ^value);
			}
			property VNode ^Right
			{
				VNode ^get();
				void set(VNode ^value);
			}

			property VNode ^Parent
			{
				VNode ^get();
				void set(VNode ^value);
			}


			void Replace(VNode ^childOld, VNode ^childNew);

			static VDataNode ^LeftDataNode(VNode ^current);

			static VDataNode ^RightDataNode(VNode ^current);

			static VEdgeNode ^EdgeToRightDataNode(VNode ^current);

			static VDataNode ^FindDataNode(VNode ^root, double ys, double x);

			/// <summary>
			/// Will return the new root (unchanged except in start-up)
			/// </summary>
		public:
			static VNode ^ProcessDataEvent(VDataEvent ^e, VNode ^root, VoronoiGraph ^vg, double ys, array<VDataNode^> ^%circleCheckList);
			static VNode ^ProcessCircleEvent(VCircleEvent ^e, VNode ^root, VoronoiGraph ^vg, [System::Runtime::InteropServices::Out] array<VDataNode^> ^%circleCheckList);
			static VCircleEvent ^CircleCheckDataNode(VDataNode ^n, double ys);

			static void CleanUpTree(VNode ^Root);

		};

		private ref class VDataNode : VNode
		{
		public:
			VDataNode(Vector2 dp);
			initonly Vector2 DataPoint;
		};

		private ref class VEdgeNode : VNode
		{
		public:
			VEdgeNode(VoronoiEdge ^e, bool flipped);
			initonly VoronoiEdge ^Edge;
			initonly bool Flipped;
			double Cut(double ys, double x);
		};

	}
}
