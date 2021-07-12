#pragma once

#include <string>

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
	/// Visibility State of a Group
	/// </summary>
	enum class VisibleStateEnum
	{
		/// <summary>
		/// All Layers are Visible
		/// </summary>
		vsALL_VISIBLE = 0,

		/// <summary>
		/// All Layers are Hidden
		/// </summary>
		vsALL_HIDDEN = 1,

		/// <summary>
		/// Mixed Layer Visibility
		/// </summary>
		vsPARTIAL_VISIBLE = 2,
	};

	class ColorInfo
	{
//		#region "Member Variables"

	public:
		Color StartColor;
		Color EndColor;
		std::wstring Caption;
		bool IsTransparent = false;

//		#endregion

		ColorInfo(Color start, Color end, const std::wstring &pCaption, bool transparent);
		ColorInfo(Color start, Color end, const std::wstring &pCaption);

		ColorInfo() = default;
	};

	class DragInfo
	{
//		#region "Member Variables"
	public:
		bool Dragging = false;
		bool MouseDown = false;
		bool LegendLocked = false;
		int DragLayerIndex = 0;
		int DragGroupIndex = 0;
		int TargetGroupIndex = 0;
		int TargetLayerIndex = 0;
		int StartY = 0;
		//public int StopY;
//		#endregion

		DragInfo();
		void Reset();

		bool getDraggingLayer() const;
		void StartGroupDrag(int MouseY, int GroupIndex);

		void StartLayerDrag(int MouseY, int GroupIndex, int LayerIndex);

//		private void StartDrag(int MouseY,int groupIndex, int LayerIndex)
//		{
//			MouseDown = true;
//			DragGroupIndex = groupIndex;
//			DragLayerIndex = LayerIndex;
//			StartY = MouseY;
//		}
	};
}
