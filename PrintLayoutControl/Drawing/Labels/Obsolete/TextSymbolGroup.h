#pragma once

#include "../../LegendItem.h"
#include "ITextSymbolGroup.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ILabelSymbolizer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILabel; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILegendItem; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class Descriptor; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/18/2008 9:01:45 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::ComponentModel;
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
	namespace Drawing
	{


		/// <summary>
		/// SymbolGroup
		/// </summary>
		public ref class TextSymbolGroup : LegendItem, ITextSymbolGroup
		{


			#pragma region Private Variables

		private:
			ILabelSymbolizer ^_selectionSymbolizer;
			ILabelSymbolizer ^_symbolizer;
			IList<int> ^_regularLabels;
			IList<int> ^_selectedLabels;
			int _count = 0;




			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new empty instance of the symbol group, with the expectation of having members added to it.
			/// </summary>
		public:
			TextSymbolGroup();

			/// <summary>
			/// Creates a TextSymbolGroup that will work with the specified count instead of working based
			/// on the list of actual labels.
			/// </summary>
			/// <param name="count">An integer representing how many label indices should be tracked.</param>
			TextSymbolGroup(int count);



		private:
			void Configure();



			#pragma endregion

			#pragma region Methods

		public:
			virtual Size ^GetLegendSymbolSize() override;

			/// <summary>
			/// Add a new integer into this group.
			/// </summary>
			/// <param name="label">The integer index to be added to the group.</param>
			/// <returns>Boolean, false if the integer was already in this group.</returns>
			virtual bool Add(ILabel ^label) sealed;

			/// <summary>
			/// Specifies tht 
			/// </summary>
			/// <param name="item"></param>
			/// <returns></returns>
			virtual bool CanReceiveItem(ILegendItem ^item) override;

			/// <summary>
			/// Removes all the selected indices and returns them to the regular indices.
			/// This returns a list of the indices that were changed.
			/// </summary>
			/// <returns>Returns a list of label indices that were changed</returns>
			virtual IList<int> ^Clear() sealed;


			/// <summary>
			/// Selects a single label 
			/// </summary>
			/// <param name="label">The integer label to select</param>
			virtual void Select(int label) sealed;

			/// <summary>
			/// Unselect a single label in this group.
			/// </summary>
			/// <param name="label">The integer label</param>
			virtual void UnSelect(int label) sealed;


			#pragma endregion

			#pragma region Properties



			/// <summary>
			/// Gets or sets the list of regular labels based on their index in the actual list of labels
			/// </summary>
			property IList<int> ^RegularLabels
			{
				virtual IList<int> ^get();
				virtual void set(IList<int> ^value);
			}

			/// <summary>
			/// Gets or sets the list of selected labels based on their index in the actual list of labels
			/// </summary>
			property IList<int> ^SelectedLabels
			{
				virtual IList<int> ^get();
				virtual void set(IList<int> ^value);
			}

			/// <summary>
			/// Gets or sets the set of symbolic characteristics that should be used for drawing selected labels.
			/// </summary>
			property ILabelSymbolizer ^SelectionSymbolizer
			{
				virtual ILabelSymbolizer ^get();
				virtual void set(ILabelSymbolizer ^value);
			}
			/// <summary>
			/// Gets or sets the text symbolizer for this group of labels
			/// </summary>
			property ILabelSymbolizer ^Symbolizer
			{
				virtual ILabelSymbolizer ^get();
				virtual void set(ILabelSymbolizer ^value);
			}

			#pragma endregion

			/// <summary>
			///  Temporarilly handle list duplication here.  This may be replaced by more general 
			///  duplication extension methods for IList.
			/// </summary>
			/// <param name="copy"></param>
		protected:
			virtual void OnCopy(Descriptor ^copy) override;

			#pragma region ILegendItem Members

			/// <summary>
			/// Handles the drawing method for the legend symbol
			/// </summary>
			/// <param name="g">The graphics object</param>
			/// <param name="box">The box to draw a symbol in</param>
		public:
			virtual void LegendSymbol_Painted(Graphics ^g, Rectangle ^box) override;



			#pragma endregion




		};
	}
}
