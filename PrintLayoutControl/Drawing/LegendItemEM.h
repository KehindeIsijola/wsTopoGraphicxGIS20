#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ILegendItem; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFrame; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/4/2009 8:35:43 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


using namespace System::Collections::Generic;
using namespace System::Linq;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// Contains extension methods for ILegendItems
		/// </summary>
		public ref class LegendItemEM sealed abstract
		{

			#pragma region Methods

			/// <summary>
			/// This method starts with this legend item and tests to see if it can contain
			/// the specified target.  As it moves up the 
			/// </summary>
			/// <param name="startItem">This legend item</param>
			/// <param name="dropItem">The target legend item to test</param>
			/// <returns>An ILegendItem that is one of the parent items of this item, but that can receive the target.</returns>
		public:
			static ILegendItem ^GetValidContainerFor(ILegendItem ^startItem, ILegendItem ^dropItem);

			/// <summary>
			/// Given the starting position, which might not be able to contain the drop item,
			/// determine the index in the valid container where this item should end up.
			/// </summary>
			/// <param name="startItem">The legend item that may not be a sibling or be able to contain the drop item</param>
			/// <param name="dropItem">The item being added to the legend</param>
			/// <returns>The integer index of the valic container where insertion should occur when dropping onto this item.</returns>
			static int InsertIndex(ILegendItem ^startItem, ILegendItem ^dropItem);

		private:
			static ILegendItem ^GetInsertTarget(ILegendItem ^startItem, ILegendItem ^dropItem);

			/// <summary>
			/// Searches through the LegendItems recursively, looking for the 0 index
			/// member of the deepest part of the tree.
			/// </summary>
			/// <param name="self"></param>
			/// <returns></returns>
		public:
			static ILegendItem ^BottomMember(ILegendItem ^self);

			/// <summary>
			/// This method starts with this legend item and searches through the
			/// parent groups until it finds a valid mapframe.
			/// </summary>
			/// <param name="self">The ILegendItem to start from</param>
			/// <returns>The IMapFrame that contains this item.</returns>
			static IFrame ^ParentMapFrame(ILegendItem ^self);

			#pragma endregion

			#pragma region Properties



			#pragma endregion



		};
	}
}
