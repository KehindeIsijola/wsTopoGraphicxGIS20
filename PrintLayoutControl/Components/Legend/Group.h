#pragma once

#include "Legend.h"
#include "ILegend.h"
#include "/TopoGraphicxGIS20/Drawing/LegendItem.h"
#include "/TopoGraphicxGIS20/Drawing/ILayerCollection.h"
#include "/TopoGraphicxGIS20/Drawing/LayerCollection.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
//namespace TopoGraphicxGIS { namespace Components { ref class ILegend; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 1/20/2009 2:18:42 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// Group
		/// </summary>
		public ref class Group : LegendItem
		{



			#pragma region Private Variables


		private:
			String ^_tag;
			ILayerCollection ^_layers;
			Image ^_image;
			int _handle = 0;
			bool _stateLocked = false;
			ILegend ^_legend;
			IGroup ^_parent;
			List<IGroup^> ^_children;


			#pragma endregion

			#pragma region Constructor

			/// <summary>
			/// Creates a new instance of the group class
			/// </summary>
		public:
			Group();

			#pragma endregion

			virtual Size ^GetLegendSymbolSize() override;

			#pragma region Methods

			/// <summary>
			/// Groups can contain either layers or groups, but not items like
			/// symbolizers or colorbreaks.
			/// </summary>
			/// <param name="item"></param>
			/// <returns></returns>
			virtual bool CanReceiveItem(ILegendItem ^item) override;

			/// <summary>
			/// Gets the layer handle of the specified layer
			/// </summary>
			/// <param name="PositionInGroup">0 based index into list of layers</param>
			/// <returns>Layer's handle on success, -1 on failure</returns>
			int LayerHandle(int PositionInGroup);

			/// <summary>
			/// Handles what happens when this group is instructed to draw itself to the legend.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="box"></param>
			virtual void LegendSymbol_Painted(Graphics ^g, Rectangle ^box) override;



			/// <summary>
			/// Returns a snapshot image of this group
			/// </summary>
			/// <param name="imgWidth">Width in pixels of the returned image (height is determined by the number of layers in the group)</param>
			/// <returns>Bitmap of the group and sublayers (expanded)</returns>
			virtual Bitmap ^SnapShot(int imgWidth);

			#pragma endregion

			#pragma region Properties


			/// <summary>
			/// Gets the integer handle for this group
			/// </summary>
			property int Handle
			{
				virtual int get();
			protected:
				virtual void set(int value);
			}

			/// <summary>
			/// Gets the integer count of layers.  This can also be accessed through Layers.Count.
			/// </summary>
			property int LayerCount
			{
				int get();
			}

			/// <summary>
			/// gets or sets the list of layers.
			/// </summary>
			property ILayerCollection ^Layers
			{
				virtual ILayerCollection ^get();
			protected:
				virtual void set(ILayerCollection ^value);
			}

			/// <summary>
			/// Gets or sets the visibility of the layers within this group.
			/// Note: When reading this property, it returns true if any layer is visible within
			/// this group
			/// </summary>
			property bool LayersVisible
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets the legend that this group belongs to... regardless of how deep the item is.
			/// </summary>
			property ILegend ^Legend
			{
				virtual ILegend ^get();
			protected:
				virtual void set(ILegend ^value);
			}


			/// <summary>
			/// Gets or sets the icon
			/// </summary>
			property Image ^Icon
			{
				Image ^get();
				void set(Image ^value);
			}



			/// <summary>
			/// Gets the parent group of this group. 
			/// </summary>
			property IGroup ^ParentGroup
			{
				virtual IGroup ^get();
			protected:
				virtual void set(IGroup ^value);
			}


			/// <summary>
			/// gets or sets the locked property, which prevents the user from changing the visual state 
			/// except layer by layer
			/// </summary>
			property bool StateLocked
			{
				bool get();
				void set(bool value);
			}



			/// <summary>
			/// Gets or sets the tag for this group.
			/// </summary>
			property String ^Tag
			{
				String ^get();
				void set(String ^value);
			}

			#pragma endregion






			// Inherited via ILegendItem
			virtual event System::EventHandler ^ ItemChanged;

			virtual event System::EventHandler ^ RemoveItem;

			virtual TopoGraphicxGIS::Drawing::ILegendItem ^ GetParentItem();

			virtual void SetParentItem(TopoGraphicxGIS::Drawing::ILegendItem ^value);

};
	}
}
