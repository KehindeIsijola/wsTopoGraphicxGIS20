#pragma once

#include "Position.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace GeometriesGraph { ref class Label; } }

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

using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace GeometriesGraph
	{
		/// <summary>
		/// A Depth object records the topological depth of the sides
		/// of an Edge for up to two Geometries.
		/// </summary>
		public ref class Depth
		{
			/// <summary>
			/// 
			/// </summary>
		private:
			static constexpr int Null = -1;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="location"></param>
			/// <returns></returns>
		public:
			static int DepthAtLocation(Locations ^location);

		private:
			array<int, 2> ^depth = gcnew array<int, 2>(2,3);

			/// <summary>
			/// 
			/// </summary>
		public:
			Depth();

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <param name="posIndex"></param>
			/// <returns></returns>
			virtual int GetDepth(int geomIndex, Positions posIndex);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <param name="posIndex"></param>
			/// <param name="depthValue"></param>
			virtual void SetDepth(int geomIndex, Positions posIndex, int depthValue);

			/// <summary>
			/// Calls GetDepth and SetDepth.
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <param name="posIndex"></param>
			/// <returns></returns>
			property int default[int, Positions]
			{
				virtual int get(int geomIndex, Positions posIndex);
				virtual void set(int geomIndex, Positions posIndex, int value);
			}

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <param name="posIndex"></param>
			/// <returns></returns>
			virtual Locations ^GetLocation(int geomIndex, Positions posIndex);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <param name="posIndex"></param>
			/// <param name="location"></param>
			virtual void Add(int geomIndex, Positions posIndex, Locations ^location);

			/// <summary>
			/// A Depth object is null (has never been initialized) if all depths are null.
			/// </summary>
			virtual bool IsNull();

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <returns></returns>
			virtual bool IsNull(int geomIndex);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <param name="posIndex"></param>
			/// <returns></returns>
			virtual bool IsNull(int geomIndex, Positions posIndex);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="lbl"></param>
			virtual void Add(Label ^lbl);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geomIndex"></param>
			/// <returns></returns>
			virtual int GetDelta(int geomIndex);

			/// <summary>
			/// Normalize the depths for each point, if they are non-null.
			/// A normalized depth
			/// has depth values in the set { 0, 1 }.
			/// Normalizing the depths
			/// involves reducing the depths by the same amount so that at least
			/// one of them is 0.  If the remaining value is > 0, it is set to 1.
			/// </summary>
			virtual void Normalize();

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			virtual String ^ToString() override;
		};
	}
}
