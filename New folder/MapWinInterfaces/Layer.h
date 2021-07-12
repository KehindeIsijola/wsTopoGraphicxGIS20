#pragma once

#include "Legend.h"
#include <string>
#include <vector>
#include <cmath>
#include <stdexcept>
#include <any>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace LegendControl { class LayerElement; }
namespace LegendControl { class Legend; }

// --------------------------------------------------------------------------------------------------------------------
// <copyright company="" file="Layer.cs">
//   MapWindow GIS community
// </copyright>
// <summary>
//   One layer within the legend
// </summary>
// 
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License");
// you may not use this file except in compliance with the License. You may obtain a copy of the License at
// http://www.mozilla.org/MPL/
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF
// ANY KIND, either express or implied. See the License for the specificlanguage governing rights and
// limitations under the License.
//
// The Original Code is MapWindow Open Source.
//
// The Initial Developer of this version of the Original Code is Daniel P. Ames using portions created by
// Utah State University and the Idaho National Engineering and Environmental Lab that were released as
// public domain in March 2004.
//
// Contributor(s): (Open source contributors should list themselves and their modifications here).
// 18 Jan. 2012: Start making the file StyleCop compliant
// --------------------------------------------------------------------------------------------------------------------

namespace LegendControl
{
//	#region


	using namespace MapWindow::Interfaces;

	using namespace MapWinGIS;

//	#endregion

	/// <summary>
	/// One layer within the legend
	/// </summary>
	class Layer
	{
	private:
		bool privateHideFromLegend = false;
		eLayerType privateType = static_cast<eLayerType>(0);

//		#region Constants and Fields

		/// <summary>
		///   If you wish to display a caption (e.g. "Region") above the legend items for a stipple scheme, set this.
		///   Set to "" to disable.
		/// </summary>
	public:
		std::wstring ColorSchemeFieldCaption = std::wstring::Empty;

		/// <summary>
		///   Tells the legend how high your custom rendered legend will be, so that it can
		///   arrange items around it.
		/// </summary>
		ExpansionBoxCustomHeight ExpansionBoxCustomHeightFunction;

		/// <summary>
		///   Allows you to render the expanded region of a layer yourself. Useful with ExpansionBoxForceAllowed=true.
		///   If you use this, you must also set ExpansionBoxCustomHeightFunction.
		/// </summary>
		ExpansionBoxCustomRenderer ExpansionBoxCustomRenderFunction;

		/// <summary>
		///   Allows you to force the expansion box option to be shown, e.g. you're planning to use ExpansionBoxCustomRenderFunction.
		/// </summary>
		bool ExpansionBoxForceAllowed = false;

		/// <summary>
		///   Provides the legend with the hatching scheme information if you wish the layer
		///   to display hatching information as well as color scheme information.
		/// </summary>
		ShapefileFillStippleScheme *HatchingScheme;

		/// <summary>
		///   Indicates what field index should be used for displaying map tooltips.
		/// </summary>
		int MapTooltipFieldIndex = -1;

		/// <summary>
		///   Indicates whether map tooltips should be shown for this layer.
		/// </summary>
		bool MapTooltipsEnabled = false;

		/// <summary>
		///   If you wish to display a caption (e.g. "State Name") above the legend items for a point image scheme, set this.
		///   Set to "" to disable.
		/// </summary>
		std::wstring PointImageFieldCaption = std::wstring::Empty;

		/// <summary>
		///   Provides the legend with the point image scheme information if you wish the layer
		///   to display point image information as well as color scheme information.
		/// </summary>
		ShapefilePointImageScheme *PointImageScheme;

		/// <summary>
		///   If you wish to display a caption (e.g. "State Name") above the legend items for a coloring scheme, set this.
		///   Set to "" to disable.
		/// </summary>
		std::wstring StippleSchemeFieldCaption = std::wstring::Empty;

		/// <summary>
		///   (Doesn't apply to line shapefiles)
		///   Indicates whether the vertices of a line or polygon are visible.
		/// </summary>
		bool VerticesVisible = false;

		/// <summary>
		///   Stores custom objects associated with layer
		/// </summary>
		Hashtable *m_CustomObjects;

		/// <summary>
		/// The elements.
		/// </summary>
		std::vector<LayerElement*> Elements; // size and positions of elements

		/// <summary>
		/// The m_small icon was drawn.
		/// </summary>
		bool m_smallIconWasDrawn = false;

		/// <summary>
		///   Color Scheme information for this layer
		/// </summary>
	protected:
		ArrayList *ColorLegend;

		/// <summary>
		///   If an image layer, this tells us if the layer contains transparency
		/// </summary>
		bool HasTransparency = false;

		/// <summary>
		///   Top of this Layer
		/// </summary>
		int Top = 0;

		/// <summary>
		///   Handle to this Layer (within the MapWinGIS.Map)
		/// </summary>
		int m_Handle = 0; // handle of the associate layer from the Map Object

		/// <summary>
		/// The m_ legend.
		/// </summary>
	private:
		Legend *const m_Legend;

		/// <summary>
		/// The m_ expanded.
		/// </summary>
		bool m_Expanded = false;

		/// <summary>
		/// The m_ icon.
		/// </summary>
		std::any m_Icon;

		/// <summary>
		/// The m_ use dynamic visibility.
		/// </summary>
		bool m_UseDynamicVisibility = false;

		/// <summary>
		/// The m_height.
		/// </summary>
		int m_height = 0;

//		#endregion

//		#region Constructors and Destructors

		/// <summary>
		/// Initializes a new instance of the <see cref="Layer"/> class. 
		/// Constructor
		/// </summary>
		/// <param name="leg">
		/// The leg.
		/// </param>
	public:
		virtual ~Layer()
		{
			delete HatchingScheme;
			delete PointImageScheme;
			delete m_CustomObjects;
			delete ColorLegend;
			delete m_Legend;
		}

		Layer(Legend *leg);

		/// <summary>
		/// Finalizes an instance of the <see cref="Layer"/> class. 
		///   Destructor
		/// </summary>
	private:
//C# TO C++ CONVERTER WARNING: Unlike C#, there is no automatic call to this finalizer method in native C++:
		void Finalize();

//		#endregion

//		#region Public Properties

		/// <summary>
		///   Gets or sets whether or not the Layer is expanded.  This shows or hides the
		///   layer's Color Scheme (if one exists).
		/// </summary>
	public:
		bool getExpanded() const;

		void setExpanded(bool value);

		/// <summary>
		///   Gets the Handle for this layer
		/// </summary>
		int getHandle() const;

		/// <summary>
		/// Gets Height.
		/// </summary>
		int getHeight() const;

		/// <summary>
		///   Indicates whether to skip over the layer when drawing the legend.
		/// </summary>
		bool getHideFromLegend() const;
		void setHideFromLegend(bool value);

		/// <summary>
		///   Gets or sets the icon that appears next to this layer in the legend.
		///   Setting this value to null(nothing) removes the icon from the legend
		///   and sets it back to the default icon.
		/// </summary>
		std::any getIcon() const;

		void setIcon(const std::any &value);

		/// <summary>
		///   Gets or sets the maximium scale at which the layer is still visible when dynamic visiblity is used
		/// </summary>
		double getMaxVisibleScale() const;

		void setMaxVisibleScale(double value);

		/// <summary>
		///   Gets or sets the minimum scale at which the layer is still visible when dynamic visiblity is used
		/// </summary>
		double getMinVisibleScale() const;

		void setMinVisibleScale(double value);

		/// <summary>
		///   Indicates whether to skip over the layer when saving a project.
		/// </summary>
		bool getSkipOverDuringSave() const;

		void setSkipOverDuringSave(bool value);

		/// <summary>
		///   Gets or sets the data type of the layer.
		///   Note:  This property should only be set when specifying a
		///   grid layer.  Shapefile layers and image layers are automatically
		///   set to the correct value
		/// </summary>
		eLayerType getType() const;
		void setType(eLayerType value);

		/// <summary>
		///   Specifies whether or not the layer should be using dynamic visibility.  The legend will draw the check box grey if the layer is using dynamic visibility.
		/// </summary>
		bool getUseDynamicVisibility() const;

		void setUseDynamicVisibility(bool value);

		/// <summary>
		///   Gets or Sets the visibility of the layer
		/// </summary>
		bool getVisible() const;

		void setVisible(bool value);

//		#endregion

//		#region Properties

		/// <summary>
		/// Sets NewColorLegend.
		/// </summary>
	private:
		void setNewColorLegend(const std::any &value);

//		#endregion

//		#region Public Methods and Operators

		/// <summary>
		/// Returns custom object for specified key
		/// </summary>
		/// <param name="key">
		/// The key.
		/// </param>
		/// <returns>
		/// The get custom object.
		/// </returns>
	public:
		std::any GetCustomObject(const std::wstring &key);

		/// <summary>
		/// Regenerates the Color Scheme associate with this layer and
		///   causes the control to redraw itself.
		/// </summary>
		void Refresh();

		/// <summary>
		/// Sets custom object associated with layer
		/// </summary>
		/// <param name="obj">
		/// The obj.
		/// </param>
		/// <param name="key">
		/// The key.
		/// </param>
		void SetCustomObject(std::any obj, const std::wstring &key);

		/// <summary>
		/// Gets a snapshot (bitmap) of the layer
		/// </summary>
		/// <returns>
		/// Bitmap if successful, null (nothing) otherwise
		/// </returns>
		Bitmap *Snapshot();

		/// <summary>
		/// Gets a snapshot (bitmap) of the layer
		/// </summary>
		/// <param name="imgWidth">
		/// Desired width in pixels of the snapshot
		/// </param>
		/// <returns>
		/// Bitmap if successful, null (nothing) otherwise
		/// </returns>
		Bitmap *Snapshot(int imgWidth);

		/// <summary>
		/// Calculates the height of the given category
		/// </summary>
		/// <param name="options">
		/// </param>
		/// <returns>
		/// The get_ category height.
		/// </returns>
		int get_CategoryHeight(ShapeDrawingOptions *options);

		/// <summary>
		/// Returns the width of icon for specified set of options
		/// </summary>
		/// <param name="options">
		/// The options.
		/// </param>
		/// <returns>
		/// The get_ category width.
		/// </returns>
		int get_CategoryWidth(ShapeDrawingOptions *options);

		/// <summary>
		/// Calculates the maximium width of the icon for the layer going through all categories
		/// </summary>
		/// <param name="sf">
		/// The sf.
		/// </param>
		/// <returns>
		/// The get_ max icon width.
		/// </returns>
		int get_MaxIconWidth(Shapefile *sf);

//		#endregion

//		#region Methods

		/// <summary>
		/// Calculates the height of the layer
		/// </summary>
		/// <param name="UseExpandedHeight">
		/// If True, the height returned is the expanded height. Otherwise, the height is the displayed height of the layer
		/// </param>
		/// <returns>
		/// Height of layer(depends on 'Expanded' state of the layer)
		/// </returns>
	protected:
		int CalcHeight(bool UseExpandedHeight);

		/// <summary>
		/// Calculates the height of a layer
		/// </summary>
		/// <returns>
		/// Height of layer(depends on Expanded state of the layer)
		/// </returns>
		int CalcHeight();

//		#endregion
	};
}
