#pragma once

#include <string>
#include <any>

// ----------------------------------------------------------------------------
// MapWindow.Controls.Globals: GIS tool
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
			class GisTool : public IGisTool
			{
			private:
				std::wstring m_name;
				std::wstring m_description;
				std::wstring m_key;
				std::any m_tag;
				TreeNode *m_node;

				/// <summary>
				/// Creates a new instance of GIS tool class
				/// </summary>
			public:
				virtual ~GisTool()
				{
					delete m_node;
				}

				GisTool(const std::wstring &name, const std::wstring &key, const std::wstring &description);

				/// <summary>
				/// The reference to the underlying node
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
				/// Gets or sets the key of the tool
				/// </summary>
				std::wstring getKey() const override;
				void setKey(const std::wstring &value) override;
			};
		}
	}
}
