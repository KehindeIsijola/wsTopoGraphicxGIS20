#pragma once

#include <string>
#include <vector>
#include <any>
#include "exceptionhelper.h"
#include "tangible_event.h"
#include "floating_point_to_integer.h"

// ----------------------------------------------------------------------------
// MapWindow.Controls.Globals: GIS toolbox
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
			/// Gistoolbox control
			/// </summary>
			class GisToolbox : public SplitContainer, public IGisToolBox
			{
				// icon indices
			public:
				static constexpr int ICON_FOLDER = 0;
				static constexpr int ICON_FOLDER_OPEN = 1;
				static constexpr int ICON_TOOL = 2;

				// tree view
			private:
				TreeView *m_tree = nullptr;

				// text box to show descriptions
				RichTextBox *m_textbox = nullptr;

		//		#region Initialization
				/// <summary>
				/// Creates a new instance of GIS toolbox class
				/// </summary>
			public:
				virtual ~GisToolbox()
				{
					delete m_tree;
					delete m_textbox;
				}

				GisToolbox();

				/// <summary>
				/// Shows group description
				/// </summary>
			private:
				void GisToolbox_GroupSelected(IGisToolboxGroup *group, bool &handled);

				/// <summary>
				/// Shows tool description
				/// </summary>
				void GisToolbox_ToolSelected(IGisTool *tool, bool &handled);

				/// <summary>
				/// Initializes image list
				/// </summary>
				void InitImageList();
		//		#endregion

		//		#region IGisToolBox Members

				/// <summary>
				/// Fired when user clicks on tool to run it
				/// </summary>
			public:
				TangibleEvent<ToolSelectedDelegate> *ToolClicked = new TangibleEvent<ToolSelectedDelegate>();

				/// <summary>
				/// Passes the event to all listeners
				/// </summary>
			private:
				void FireToolClicked(IGisTool *tool, bool &handled);

				/// <summary>
				/// Fired when tool is selected
				/// </summary>
			public:
				TangibleEvent<ToolSelectedDelegate> *ToolSelected = new TangibleEvent<ToolSelectedDelegate>();

				/// <summary>
				/// Passes the event to all listeners
				/// </summary>
			private:
				void FireToolSelected(IGisTool *tool, bool &handled);

				/// <summary>
				/// Fired when group is selected
				/// </summary>
			public:
				TangibleEvent<GroupSelectedDelegate> *GroupSelected = new TangibleEvent<GroupSelectedDelegate>();

				/// <summary>
				/// Passes the event to all listeners
				/// </summary>
			private:
				void FireGroupSelected(IGisToolboxGroup *group, bool &handled);

				/// <summary>
				/// Returns list of groups located on the first level of toolbox.
				/// The list is gathered dynamically from nodes on each call, so better not to call it repeatedly
				/// </summary>
			public:
				IGisToolboxGroups *getGroups() const override;

				/// <summary>
				/// Returns list of all tools in the toolbox
				/// </summary>
				std::vector<IGisTool*> getTools() const override;

				/// <summary>
				/// Creates a new instance of GisTool class
				/// </summary>
				IGisTool *CreateTool(const std::wstring &name, const std::wstring &key) override;

				/// <summary>
				/// Creates a new instance of GisToolboxGroup class
				/// </summary>
				IGisToolboxGroup *CreateGroup(const std::wstring &name, const std::wstring &description) override;

				/// <summary>
				/// Expands all the groups up to the specified level
				/// </summary>
				void ExpandGroups(int level) override;

				/// <summary>
				/// Recursively expans all the child groups up to the specified level
				/// </summary>
			private:
				void expandGroups(IGisToolboxGroups *groups, int level);
		//		#endregion

		//		#region TreeView events
				/// <summary>
				/// Sets the closed state of folder
				/// </summary>
				void m_GeoprocessingTree_BeforeCollapse(std::any sender, System::Windows::Forms::TreeViewCancelEventArgs *e);

				/// <summary>
				/// Sets the opened state of folder
				/// </summary>
				void m_GeoprocessingTree_BeforeExpand(std::any sender, System::Windows::Forms::TreeViewCancelEventArgs *e);

				/// <summary>
				/// Fires events, sets the same icons for selected mode as for regular mode
				/// </summary>
				void m_GeoprocessingTree_AfterSelect(std::any sender, System::Windows::Forms::TreeViewEventArgs *e);

				/// <summary>
				/// Generates tool clicked event for plug-ins
				/// </summary>
				void m_tree_NodeMouseDoubleClick(std::any sender, TreeNodeMouseClickEventArgs *e);
		//		#endregion
			};
		}
	}
}
