#pragma once

#include "Layers.h"
#include "LegendObjects.h"
#include <string>
#include <stdexcept>
#include <any>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace LegendControl { class Legend; }
namespace LegendControl { class Layer; }

//********************************************************************************************************
//The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
//you may not use this file except in compliance with the License. You may obtain a copy of the License at 
//http://www.mozilla.org/MPL/ 
//Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
//ANY KIND, either express or implied. See the License for the specificlanguage governing rights and 
//limitations under the License. 
//
//The Original Code is MapWindow Open Source. 
//
//The Initial Developer of this version of the Original Code is Daniel P. Ames using portions created by 
//Utah State University and the Idaho National Engineering and Environmental Lab that were released as 
//public domain in March 2004.  
//
//Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

namespace LegendControl
{
	/// <summary>
	/// Summary description for Group.
	/// </summary>
	class Group
	{
//		#region "Member Variables"

	private:
		std::wstring m_Caption;

		/// <summary>
		/// A string that a developer can use to hold misc. information about this group
		/// </summary>
	public:
		std::wstring Tag;
	private:
		std::any m_Icon;
		bool m_Expanded = false;
		int m_Height = 0;
		Legend *m_Legend;

		/// <summary>
		/// The Handle for this Group
		/// </summary>
	protected:
		int m_Handle = 0;

		/// <summary>
		/// The top position of this group
		/// </summary>
		int Top = 0;

		/// <summary>
		/// List of All Layers contained within this group
		/// </summary>
		ArrayList *Layers;

	private:
		VisibleStateEnum m_VisibleState = static_cast<VisibleStateEnum>(0);

	protected:
		bool m_StateLocked = false;
//		#endregion

		/// <summary>
		/// Constructor
		/// </summary>
	public:
		virtual ~Group()
		{
			delete m_Legend;
			delete Layers;
		}

		Group(Legend *leg);
		/// <summary>
		/// Destructor
		/// </summary>
	private:
//C# TO C++ CONVERTER WARNING: Unlike C#, there is no automatic call to this finalizer method in native C++:
		void Finalize();

		/// <summary>
		/// Gets or sets the Text that appears in the legend for this group
		/// </summary>
	public:
		std::wstring getText() const;
		void setText(const std::wstring &value);

		/// <summary>
		/// Gets or sets the icon that appears next to this group in the legend.
		/// Setting this value to null(nothing) removes the icon from the legend
		/// </summary>
		std::any getIcon() const;
		void setIcon(const std::any &value);

		/// <summary>
		/// Gets the number of layers within this group
		/// </summary>
		int getLayerCount() const;

		/// <summary>
		/// 
		/// </summary>
		Layer *operator [](int LayerPosition);

		/// <summary>
		/// Gets the Handle (a unique identifier) to this group
		/// </summary>
		int getHandle() const;

		/// <summary>
		/// Looks up a Layer by Handle within this group
		/// </summary>
		/// <param name="Handle">Handle of the Layer to lookup</param>
		/// <returns>Layer item if successful, null (nothing) on failure</returns>
	protected:
		Layer *LayerByHandle(int Handle);

		/// <summary>
		/// Gets the Layer's position (index) within a group
		/// </summary>
		/// <param name="Handle">Layer Handle</param>
		/// <returns>0-Based index of the Layer on success, -1 on failure</returns>
		int LayerPositionInGroup(int Handle);

		/// <summary>
		/// Gets the layer handle of the specified layer
		/// </summary>
		/// <param name="PositionInGroup">0 based index into list of layers</param>
		/// <returns>Layer's handle on success, -1 on failure</returns>
	public:
		int LayerHandle(int PositionInGroup);

		/// <summary>
		/// Gets or sets whether or not the group is expanded.  This shows or hides the 
		/// layers within this group
		/// </summary>
		bool getExpanded() const;
		void setExpanded(bool value);

		/// <summary>
		/// Gets the drawing height of the group
		/// </summary>
	protected:
		int getHeight() const;

		/// <summary>
		/// Calculates the expanded height of the group
		/// </summary>
		int getExpandedHeight() const;


		/// <summary>
		/// Recalculates the Height of the Group
		/// </summary>
		void RecalcHeight();

		/// <summary>
		/// Gets or sets the visibility of the layers within this group.
		/// Note: When reading this property, it returns true if any layer is visible within
		/// this group
		/// </summary>
	public:
		bool getLayersVisible() const;
		void setLayersVisible(bool value);

		/// <summary>
		/// Gets or Sets the Visibility State for this group
		/// Note: Set cannot be vsPARTIAL_VISIBLE
		/// </summary>
	protected:
		VisibleStateEnum getVisibleState() const;
		void setVisibleState(VisibleStateEnum value);

		/// <summary>
		/// gets or sets the locked property, which prevents the user from changing the visual state 
		/// except layer by layer
		/// </summary>
	public:
		bool getStateLocked() const;
		void setStateLocked(bool value);


	private:
		void UpdateLayerVisibility();

		/// <summary>
		/// Updates the Visibility State for this group depending on the visibility of each layer within the group.
		/// </summary>
	protected:
		void UpdateGroupVisibility();

		/// <summary>
		/// Returns a snapshot image of this group
		/// </summary>
		/// <param name="imgWidth">Width in pixels of the returned image (height is determined by the number of layers in the group)</param>
		/// <returns>Bitmap of the group and sublayers (expanded)</returns>
	public:
		System::Drawing::Bitmap *Snapshot(int imgWidth);
	};
}
