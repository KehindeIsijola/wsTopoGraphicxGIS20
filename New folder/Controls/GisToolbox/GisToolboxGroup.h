#pragma once

#include <string>
#include <any>
#include "exceptionhelper.h"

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
			/// Provides information about GIS tool
			/// </summary>
			class GisToolboxGroup : public IGisToolboxGroup
			{
			private:
				std::wstring m_name;
				std::wstring m_description;
				std::any m_tag;
				TreeNode *m_node;

				/// <summary>
				/// Creates a new instance of GIS tool class
				/// </summary>
			public:
				virtual ~GisToolboxGroup()
				{
					delete m_node;
				}

				GisToolboxGroup(const std::wstring &name, const std::wstring &description);

				/// <summary>
				/// Source tree node for the group
				/// </summary>
				TreeNode *getNode() const;

				/// <summary>
				/// Get ot sets the description of GIS tool
				/// </summary>
				std::wstring getDescription() const override;
				void setDescription(const std::wstring &value) override;

				/// <summary>
				/// Gets or sets the name of tool
				/// </summary>
				std::wstring getName() const override;
				void setName(const std::wstring &value) override;

				/// <summary>
				/// Gets or sets the tag associated with tool
				/// </summary>
				std::any getTag() const override;
				void setTag(const std::any &value) override;

				/// <summary>
				/// Gets list of child groups fro current group
				/// </summary>
				IGisToolboxGroups *getSubGroups() const override;

				/// <summary>
				/// Gets list of tools for current group
				/// </summary>
				IGisTools *getTools() const override;

				/// <summary>
				/// Gets or sets the expanded state of group in treeview
				/// </summary>
				bool getExpanded() const override;
				void setExpanded(bool value) override;
			};
		}
	}
}
