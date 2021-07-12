#pragma once

#include "Descriptor.h"
#include "ILegendItem.h"
#include "SymbolModes.h"
#include "LegendType.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
//namespace TopoGraphicxGIS { namespace Drawing { ref class ILegendItem; } }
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/16/2009 5:25:17 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
//using namespace System::Linq;
using namespace System::Windows::Forms;
using namespace System::Xml::Serialization;
//using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// LegendItem
		/// </summary>
		[Serializable]
		public ref class LegendItem : Descriptor, ILegendItem
		{

			#pragma region Events

			/// <summary>
			/// Occurs whenever the symbol content has been updated 
			/// </summary>
		public:
			virtual event EventHandler ^ItemChanged;

			/// <summary>
			/// Occurs whenever the item should be removed from the parent collection
			/// </summary>
			virtual event EventHandler ^RemoveItem;

			#pragma endregion

			#pragma region Private Variables

			// Legend Item properties
		private:
			String ^_legendText;
			List<MenuItem^> ^_menuItems;
			//private IChangeEventList<ILegendItem> _legendItems; // not used by TopoGraphicxGIS, but can be used by developers
			bool _checked = false;
			SymbolModes _legendSymbolMode = safe_cast<SymbolModes>(0);
			Size ^_legendSymbolSize;
			bool _isDragable = false;
			bool _isExpanded = false;
			bool _isSelected = false;
			ILegendItem ^_parentLegendItem;
			bool _isLegendGroup = false;
			LegendTypes _legendType = safe_cast<LegendTypes>(0);
			int _itemChangedSuspend = 0;
			bool _changeOccured = false;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of the legend item
			/// </summary>
		public:
			LegendItem();

			/// <summary>
			/// Configures the default settings of the legend item
			/// </summary>
		private:
			void Configure();
			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Handles updating event handlers during a copy process
			/// </summary>
			/// <param name="copy"></param>
		protected:
			virtual void OnCopy(Descriptor ^copy) override;

			/// <summary>
			/// Returns a boolean indicating whether or not this item can have other items dropped on it.
			/// By default this is false.  This can be overridden for more customized behaviors.
			/// </summary>
			/// <param name="item">The item to test for dropping.</param>
			/// <returns></returns>
		public:
			virtual bool CanReceiveItem(ILegendItem ^item);

			/// <summary>
			/// Draws the symbol for this specific category to the legend
			/// </summary>
			/// <param name="g"></param>
			/// <param name="box"></param>
			virtual void LegendSymbol_Painted(Graphics ^g, Rectangle ^box);

			/// <summary>
			/// Prints the formal legend content without any resize boxes or other notations.
			/// </summary>
			/// <param name="g">The graphics object to print to</param>
			/// <param name="font">The system.Drawing.Font to use for the lettering</param>
			/// <param name="fontColor">The color of the font</param>
			/// <param name="maxExtent">Assuming 0,0 is the top left, this is the maximum extent</param>
			virtual void PrintLegendItem(Graphics ^g, Font ^font, Color ^fontColor, SizeF ^maxExtent) sealed;

			/// <summary>
			/// Allows the ItemChanged event to fire in response to individual changes again.
			/// This will also fire the event once if there were any changes that warent it
			/// that were made while the event was suspended.
			/// </summary>
			void ResumeChangeEvent();

			/// <summary>
			/// Each suspend call increments an integer, essentially keeping track of the depth of 
			/// suspension.  When the same number of ResumeChangeEvents methods have been called
			/// as SuspendChangeEvents have been called, the suspension is aborted and the
			/// legend item is allowed to broadcast its changes.
			/// </summary>
			void SuspendChangeEvent();





			#pragma endregion

			#pragma region Properties



			/// <summary>
			/// Because these are in symbol mode, this is not used.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool Checked
			{
				virtual bool get();
				virtual void set(bool value);
			}

			/// <summary>
			/// Gets the MenuItems that should appear in the context menu of the legend for this category
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden), XmlIgnore]
			property List<MenuItem^> ^ContextMenuItems
			{
				virtual List<MenuItem^> ^get();
				virtual void set(List<MenuItem^> ^value);
			}

			property Generic::IEnumerable<ILegendItem^> ^LegendItems 
			{
				virtual Generic::IEnumerable<ILegendItem^> ^get(); 
			}

			/// <summary>
			/// Boolean, true if changes are suspended
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden), XmlIgnore]
			property bool ChangesSuspended
			{
				bool get();
			}


			/// <summary>
			/// Gets or sets a boolean that indicates whether or not this legend item can be dragged to a new position in the legend.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool IsDragable
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets a boolean that indicates whether or not the legend should draw the child LegendItems for this category.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool IsExpanded
			{
				virtual bool get();
				virtual void set(bool value);
			}

			/// <summary>
			/// Gets or sets whether this legend item has been selected in the legend
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool IsSelected
			{
				virtual bool get();
				virtual void set(bool value);
			}



			/// <summary>
			/// Gets whatever the child collection is and returns it as an IEnumerable set of legend items
			/// in order to make it easier to cycle through those values.  This defaults to null and must
			/// be overridden in specific cases where child legend items exist.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IEnumerable<ILegendItem^> ^LegendItems
			{
				virtual IEnumerable<ILegendItem^> ^get();
			}


			/// <summary>
			/// Gets or sets the symbol mode for the legend.  By default this should be "Symbol", but this can be overridden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property SymbolModes LegendSymbolMode
			{
				virtual SymbolModes get();
			protected:
				virtual void set(SymbolModes value);
			}

			/// <summary>
			/// Gets or sets the size of the symbol to be drawn to the legend
			/// </summary>
			virtual Size ^GetLegendSymbolSize();


			/// <summary>
			/// Gets or sets the text for this category to appear in the legend.  This might be a category name,
			/// or a range of values.
			/// </summary>
			[Description("Gets or sets the text for this category to appear in the legend.")]
			[Serialize("LegendText")]
			property String ^LegendText
			{
				virtual String ^get();
				virtual void set(String ^value);
			}

			/// <summary>
			/// Gets or sets a pre-defined behavior in the legend when referring to drag and drop functionality.
			/// </summary>
			[DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden), Browsable(false)]
			property LegendTypes LegendType
			{
				virtual LegendTypes get() sealed;
			protected:
				virtual void set(LegendTypes value) sealed;
			}


			/// <summary>
			/// Gets the Parent Legend item for this category.  This should probably be the appropriate layer item.
			/// </summary>
			virtual ILegendItem ^GetParentItem();

			/// <summary>
			/// Sets the parent legend item for this category.
			/// </summary>
			/// <param name="value"></param>
			virtual void SetParentItem(ILegendItem ^value);

			/// <summary>
			/// Allows for the set behavior for the parent item to be overridden in child classes
			/// </summary>
			/// <param name="value"></param>
		protected:
			virtual void OnSetParentItem(ILegendItem ^value);



			#pragma endregion

			#pragma region Protected Methods


			/// <summary>
			/// Fires the ItemChanged event
			/// </summary>
			virtual void OnItemChanged();


			/// <summary>
			/// Fires the ItemChanged event, optionally specifying a different
			/// sender
			/// </summary>
			virtual void OnItemChanged(Object ^sender);


			/// <summary>
			/// Fires the RemoveItem event
			/// </summary>
			virtual void OnRemoveItem();



			/// <summary>
			/// If this is true, then "can receive
			/// </summary>
			[Serialize("IsLegendGroup")]
			property bool IsLegendGroup
			{
				bool get();
				void set(bool value);
			}

			#pragma endregion



		};
	}
}
