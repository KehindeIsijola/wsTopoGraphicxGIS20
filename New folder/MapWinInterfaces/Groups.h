#pragma once

#include <string>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace LegendControl { class Legend; }
namespace LegendControl { class Group; }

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
	/// Grouping of Layers within the legend
	/// </summary>
	class Groups
	{
	private:
		Legend *m_Legend;
		/// <summary>
		/// Constructor
		/// </summary>
	public:
		virtual ~Groups()
		{
			delete m_Legend;
		}

		Groups(Legend *leg);

		/// <summary>
		/// Adds a new group to the legend at the topmost position
		/// </summary>
		/// <returns>Handle to the group on success, -1 on failure</returns>
		int Add();

		/// <summary>
		/// Adds a new group to the legend at the topmost position with the specified Name (Caption)
		/// </summary>
		/// <param name="Name">The Caption for this group that appears in the legend</param>
		/// <returns>Handle to the group on success, -1 on failure</returns>
		int Add(const std::wstring &Name);

		/// <summary>
		/// Adds a new group to the legend at the topmost position with the specified Name (Caption)
		/// </summary>
		/// <param name="Name">The Caption for this group that appears in the legend</param>
		/// <param name="Position">The desired 0-based index into the list of groups in the legend</param>
		/// <returns>Handle to the group on success, -1 on failure</returns>
		int Add(const std::wstring &Name, int Position);

		/// <summary>
		/// Remove a group and all of the layers contained within the group
		/// </summary>
		/// <param name="Handle">The handle to the group to be removed</param>
		/// <returns>True on success, False on failure</returns>
		bool Remove(int Handle);

		/// <summary>
		/// Gets the number of groups currently in the legend
		/// </summary>
		int getCount() const;

		/// <summary>
		/// Allows you to iterate through the list of groups by position {get only}
		/// </summary>
		/// <param name="Position">The 0-based index into the list of groups</param>
		LegendControl::Group *operator [](int Position);

		/// <summary>
		/// Clears all groups and layers
		/// </summary>
		void Clear();

		/// <summary>
		/// Allows you to iterate through the list of groups by position {get only}
		/// </summary>
		/// <param name="Position">The 0-based index into the list of groups</param>
		/// <returns>A Group object allowing you to read/change properties, null (nothing) on failure</returns>
		LegendControl::Group *ItemByPosition(int Position);

		/// <summary>
		/// Looks up a group by handle
		/// </summary>
		/// <param name="Handle">The unique number representing that group from others</param>
		/// <returns>A Group object allowing you to read/change properties, null (nothing) on failure</returns>
		LegendControl::Group *ItemByHandle(int Handle);


		/// <summary>
		///	Finds the position (index) in the list of groups
		/// </summary>
		/// <param name="GroupHandle">The unique number representing a particular group from others in the list</param>
		/// <returns>The Position of the specified group on success, -1 on Failure</returns>
		int PositionOf(int GroupHandle);

		/// <summary>
		/// Checks if the specified handle still exists within the list of groups
		/// </summary>
		/// <param name="Handle">Group handle to validate</param>
		/// <returns>True if the Group still exists, False otherwise</returns>
		bool IsValidHandle(int Handle);

		/// <summary>
		/// Moves a specified group to a new position
		/// </summary>
		/// <param name="GroupHandle">Handle of the group to move</param>
		/// <param name="NewPos">The 0-Based index into the list of groups where this group should be placed</param>
		/// <returns>True on success, False otherwise</returns>
		bool MoveGroup(int GroupHandle, int NewPos);

		/// <summary>
		/// Collapses all groups
		/// </summary>
		void CollapseAll();

		/// <summary>
		/// Expands all groups
		/// </summary>
		void ExpandAll();
	};
}
