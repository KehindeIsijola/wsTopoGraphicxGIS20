#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ILabel; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Interfaces Alpha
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
// The Original Code is TopoGraphicxGIS.dll for the TopoGraphicxGIS 6.0 project
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{
		/// <summary>
		/// A layer or other object capable of containing 
		/// </summary>
		public interface class ILabelContainer
		{
			/// <summary>
			/// Draws every label in the layer without worrying about any collision testing
			/// or specific tests outside of this label container.  If LabelCollisionTesting
			/// is set to true, it should still do collision testing for the labels INSIDE
			/// this label container.
			/// </summary>
			void DrawLabels();


			/// <summary>
			/// The list of integers corresponds to the integer values that were returned as 
			/// keys to the GetLabelExtents dictionary.  The Layer will then draw each of the 
			/// specific lables to draw.
			/// </summary>
			/// <param name="LabelsToDraw"></param>
			void DrawLabels(List<int> ^LabelsToDraw);

			/// <summary>
			/// The integer indexed list of all the labels in this container.
			/// </summary>
			property Dictionary<int, ILabel^> ^Labels{Dictionary<int, ILabel^> ^get(); void set(Dictionary<int, ILabel^> ^value);}

			/// <summary>
			/// Gets the list of non-rotated extents for labels visible in the current display.
			/// The integer keys represent the index of the labeled item.
			/// The envelope values represent the actual rectangles that the labels occupy for
			/// collision testing.  If LabelCollisionTesting is true, then collisions should
			/// be resolved for the entire layer first based on whatever internal priority
			/// methods exist.  Only the non-colliding visible labels will be returned.
			/// </summary>
			Dictionary<int, IEnvelope^> ^GetLabelExtents();

			/// <summary>
			/// Gets the list of possibly rotated label boundaries visible in the current display.
			/// The integer keys represent the index of the labeled item.
			/// The envelope values represent the actual rectangles that the labels occupy for
			/// collision testing.  If LabelCollisionTesting is true, then collisions should
			/// be resolved for the entire layer first based on whatever internal priority
			/// methods exist.  Only the non-colliding visible labels will be returned.
			/// </summary>
			Dictionary<int, IPolygon^> ^GetRotatedLabelBounds();

			/// <summary>
			/// If this is set to true, then the only labels being sent to GetLabelExtents
			/// should be the labels that actually need to be drawn.
			/// </summary>
			property bool LabelCollisionTesting{bool get(); void set(bool value);}

			/// <summary>
			/// A priority rating for all the labels in this layer.  The higher this number,
			/// the more likely the labels from this layer are to win a collision contest
			/// between layers.
			/// </summary>
			property int Priority{int get(); void set(int value);}


		};
	}
}
