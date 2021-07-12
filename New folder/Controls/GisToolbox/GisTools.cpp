#include "GisTools.h"
#include "GisTool.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace GisToolbox
		{
			using namespace MapWindow::Interfaces;

			GisTools::GisTools(TreeNodeCollection *nodes)
			{
				if (nodes == nullptr)
				{
					throw NullReferenceException();
				}
				m_nodes = nodes;
			}

			void GisTools::Add(IGisTool *item)
			{
				GisTool *tool = dynamic_cast<GisTool*>(item);
				if (tool == nullptr)
				{
					throw InvalidCastException("Gis tool class must be created by calling GisTool.CreateTool");
				}

				m_nodes->Add(tool->getNode());
			}

			void GisTools::Clear()
			{
				for (int i = m_nodes->Count - 1; i >= 0; i++)
				{
					IGisTool *tool = dynamic_cast<IGisTool*>(m_nodes[i]->Tag);
					if (tool != nullptr)
					{
						m_nodes->RemoveAt(i);
					}
				}
			}

			bool GisTools::Contains(IGisTool *item)
			{
				if (item == nullptr)
				{
					return false;
				}

				for (int i = 0; i < m_nodes->Count; i++)
				{
					IGisTool *tool = dynamic_cast<IGisTool*>(m_nodes[i]->Tag);
					if (tool == item)
					{
						return true;
					}
				}
				return false;
			}

			void GisTools::CopyTo(std::vector<IGisTool*> &array_Renamed, int arrayIndex)
			{
				if (std::any::ReferenceEquals(array_Renamed, nullptr))
				{
					throw std::invalid_argument("Null array reference");
				}

				if (arrayIndex < 0)
				{
					throw ArgumentOutOfRangeException("Index is out of range");
				}

				if (array_Renamed.Rank > 1)
				{
					throw std::invalid_argument("Array is multi-dimensional");
				}

				std::vector<TreeNode*> nodes = m_nodes->Cast<TreeNode*>().Where([&] (std::any node)
				{
					(dynamic_cast<IGisTool*>(node->Tag) != nullptr);
				});

				for (auto node : nodes)
				{
					array_Renamed.SetValue(dynamic_cast<GisTool*>(node->Tag), arrayIndex);
					arrayIndex++;
				}
			}

			int GisTools::getCount() const
			{
				return m_nodes->Cast<TreeNode*>().Where([&] (std::any node)
				{
					(dynamic_cast<IGisTool*>(node->Tag) != nullptr);
				})->Count();
			}

			bool GisTools::getIsReadOnly() const
			{
				return m_nodes->IsReadOnly;
			}

			bool GisTools::Remove(IGisTool *item)
			{
				for (auto node : m_nodes)
				{
					if (dynamic_cast<IGisTool*>(node->Tag) == item)
					{
						m_nodes->Remove(node);
						return true;
					}
				}
				return false;
			}

			IEnumerator<IGisTool*> *GisTools::GetEnumerator()
			{
				return new ToolEnumerator(m_nodes);
			}

			System::Collections::IEnumerator *GisTools::IEnumerable_GetEnumerator()
			{
				return new ToolEnumerator(m_nodes);
			}

			GisTools::ToolEnumerator::ToolEnumerator(TreeNodeCollection *nodes)
			{
				if (nodes == nullptr)
				{
					throw NullReferenceException();
				}
				m_nodes = nodes;
			}

			std::any GisTools::ToolEnumerator::getIEnumerator_Current() const
			{
				return m_nodes[m_index]->Tag;
			}

			IGisTool *GisTools::ToolEnumerator::getCurrent() const
			{
				return static_cast<IGisTool*>(m_nodes[m_index]->Tag);
			}

			bool GisTools::ToolEnumerator::MoveNext()
			{
				do
				{
					m_index++;
					if (m_index == m_nodes->Count)
					{
						return false;
					}
					if (dynamic_cast<IGisTool*>(m_nodes[m_index]->Tag) != nullptr)
					{
						return true;
					}
				} while (true);
			}

			void GisTools::ToolEnumerator::Reset()
			{
				m_index = -1;
			}

			GisTools::ToolEnumerator::~ToolEnumerator()
			{
						delete m_nodes;
				// do nothing
			}
		}
	}
}
