#include "GisTool.h"
#include "GisToolbox.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace GisToolbox
		{
			using namespace MapWindow::Interfaces;

			GisTool::GisTool(const std::wstring &name, const std::wstring &key, const std::wstring &description)
			{
				m_name = name;
				m_description = description;
				m_key = key;
				m_tag = nullptr;
				m_node = new TreeNode();
				m_node->Text = m_name;
				m_node->ImageIndex = GisToolbox::ICON_TOOL;
				m_node->Tag = this;
			}

			TreeNode *GisTool::getNode() const
			{
				return m_node;
			}

			std::wstring GisTool::getDescription() const
			{
				return m_description;
			}

			void GisTool::setDescription(const std::wstring &value)
			{
				m_description = value;
			}

			std::wstring GisTool::getName() const
			{
				return m_name;
			}

			void GisTool::setName(const std::wstring &value)
			{
				m_name = value;
				if (m_node != nullptr)
				{
					m_node->Text = m_name;
				}
			}

			std::any GisTool::getTag() const
			{
				return m_tag;
			}

			void GisTool::setTag(const std::any &value)
			{
				m_tag = value;
			}

			std::wstring GisTool::getKey() const
			{
				return m_key;
			}

			void GisTool::setKey(const std::wstring &value)
			{
				m_key = value;
			}
		}
	}
}
