#pragma once

#include <vector>
#include <stdexcept>
#include <any>
#include "exceptionhelper.h"

// ----------------------------------------------------------------------------
// MapWindow.Controls.Globals: IGisToolboxGroups
// Author: Sergei Leschinski
// ----------------------------------------------------------------------------

namespace MapWindow
{
	namespace Controls
	{
		namespace GisToolbox
		{
			using namespace MapWindow::Interfaces;

			/// <summary>
			/// Provies access to the list of groups of group toolbox
			/// </summary>
			class GisToolboxGroups : public IGisToolboxGroups
			{
				// list of nodes in underlying treeview
			private:
				TreeNodeCollection *m_nodes = nullptr;

				/// <summary>
				/// Creates a new instance of GisToolboxGroups class. Public constructor must not be available
				/// </summary>
				/// <param name="nodes"></param>
			public:
				virtual ~GisToolboxGroups()
				{
					delete m_nodes;
				}

				GisToolboxGroups(TreeNodeCollection *nodes);

		//		#region ICollection<IGisToolboxGroup> Members
				/// <summary>
				/// Adds new tool to the group
				/// </summary>
				void Add(IGisToolboxGroup *item) override;


				/// <summary>
				/// Clears all the groups
				/// </summary>
				void Clear() override;

				/// <summary>
				/// Informs whether list of groups contain particular group
				/// </summary>
				bool Contains(IGisToolboxGroup *item) override;

				/// <summary>
				/// Copies list of group to the array
				/// </summary>
				/// <param name="array"></param>
				/// <param name="arrayIndex"></param>
				void CopyTo(std::vector<IGisToolboxGroup*> &array_Renamed, int arrayIndex) override;

				/// <summary>
				/// Returns number of groups in the list
				/// </summary>
				int getCount() const override;

				/// <summary>
				/// Get the read only flag for the collection
				/// </summary>
				bool getIsReadOnly() const override;

				/// <summary>
				/// Removes group at specified position
				/// </summary>
				bool Remove(IGisToolboxGroup *item) override;

		//		#endregion

		//		#region IEnumerable Members
				/// <summary>
				/// Get typed enumerator for collection
				/// </summary>
				IEnumerator<IGisToolboxGroup*> *GetEnumerator() override;

				/// <summary>
				/// Get untyped enumeration for collection
				/// </summary>
				System::Collections::IEnumerator *IEnumerable_GetEnumerator() override;

		//		#endregion

		//		#region Enumerator
				/// <summary>
				/// Enumerator for groups collection
				/// </summary>
			private:
				class GroupEnumerator : public System::Collections::Generic::IEnumerator<IGisToolboxGroup*>, public System::Collections::IEnumerator
				{
				private:
					TreeNodeCollection *m_nodes = nullptr;
					int m_index = -1;

					/// <summary>
					/// Creates new instance of GroupEnumerator class
					/// </summary>
					/// <param name="nodes">The list of nodes in the underlying treeview</param>
				public:
					GroupEnumerator(TreeNodeCollection *nodes);

					/// <summary>
					/// Gest the current item in the collection
					/// </summary>
					std::any getIEnumerator_Current() const override;

					/// <summary>
					/// Get the current item
					/// </summary>
					IGisToolboxGroup *getCurrent() const override;

					/// <summary>
					/// Moves to the next item
					/// </summary>
					bool MoveNext() override;

					/// <summary>
					/// Sets enumrator in the beginning of collection
					/// </summary>
					void Reset() override;

					/// <summary>
					/// Disposes the items
					/// </summary>
					~GroupEnumerator();
				};
		//		#endregion
			};
		}
	}
}
