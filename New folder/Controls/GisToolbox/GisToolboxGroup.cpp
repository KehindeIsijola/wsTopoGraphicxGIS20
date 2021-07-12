#include "GisToolboxGroup.h"
#include "GisToolbox.h"
#include "GisToolboxGroups.h"
#include "GisTools.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace GisToolbox
		{
			using namespace MapWindow::Interfaces;

			GisToolboxGroup::GisToolboxGroup(const std::wstring &name, const std::wstring &description)
			{
				m_name = name;
				m_description = description;
				m_tag = nullptr;

				m_node = new TreeNode();
				m_node->Text = name;
				m_node->ImageIndex = GisToolbox::ICON_FOLDER;
				m_node->Expand();

				m_node->Tag = this;
			}

			TreeNode *GisToolboxGroup::getNode() const
			{
				return m_node;
			}

			std::wstring GisToolboxGroup::getDescription() const
			{
				return m_description;
			}

			void GisToolboxGroup::setDescription(const std::wstring &value)
			{
				m_description = value;
			}

			std::wstring GisToolboxGroup::getName() const
			{
				return m_name;
			}

			void GisToolboxGroup::setName(const std::wstring &value)
			{
				m_name = value;
				if (m_node != nullptr)
				{
					m_node->Text = m_name;
				}
			}

			std::any GisToolboxGroup::getTag() const
			{
				return m_tag;
			}

			void GisToolboxGroup::setTag(const std::any &value)
			{
				m_tag = value;
			}

			IGisToolboxGroups *GisToolboxGroup::getSubGroups() const
			{
				if (m_node == nullptr)
				{
					throw NullReferenceException();
				}
				else
				{
					return new GisToolboxGroups(m_node->Nodes);
				}
			}

			IGisTools *GisToolboxGroup::getTools() const
			{
				return new GisTools(m_node->Nodes);
			}

			bool GisToolboxGroup::getExpanded() const
			{
				return m_node->IsExpanded;
			}

			void GisToolboxGroup::setExpanded(bool value)
			{
				if (value)
				{
					m_node->Expand();
				}
				else
				{
					m_node->Collapse();
				}
			}
		}
	}
}
