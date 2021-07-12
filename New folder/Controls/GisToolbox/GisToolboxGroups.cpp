#include "GisToolboxGroups.h"
#include "GisToolboxGroup.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace GisToolbox
		{
			using namespace MapWindow::Interfaces;

			GisToolboxGroups::GisToolboxGroups(TreeNodeCollection *nodes)
			{
				if (nodes == nullptr)
				{
					throw NullReferenceException();
				}
				m_nodes = nodes;
			}

			void GisToolboxGroups::Add(IGisToolboxGroup *item)
			{
				if (this->Equals(item))
				{
					throw InvalidOperationException();
				}

				GisToolboxGroup *group = dynamic_cast<GisToolboxGroup*>(item);
				if (group == nullptr)
				{
					throw InvalidCastException();
				}

				int i = 0;
				for (; i < m_nodes->Count; i++)
				{
					if (dynamic_cast<IGisToolboxGroup*>(m_nodes[i]->Tag) == nullptr)
					{
						break;
					}
				}

				TreeNode *node = (static_cast<GisToolboxGroup*>(item))->getNode();

				if (i < m_nodes->Count)
				{
					m_nodes->Insert(i, node);
				}
				else
				{
					m_nodes->Add(node);
				}
			}

			void GisToolboxGroups::Clear()
			{
				for (int i = m_nodes->Count - 1; i >= 0; i--)
				{
					IGisToolboxGroup *group = dynamic_cast<IGisToolboxGroup*>(m_nodes[i]->Tag);
					if (group != nullptr)
					{
						m_nodes->RemoveAt(i);
					}
				}
			}

			bool GisToolboxGroups::Contains(IGisToolboxGroup *item)
			{
				if (item == nullptr)
				{
					return false;
				}

				for (int i = 0; i < m_nodes->Count; i++)
				{
					IGisToolboxGroup *group = dynamic_cast<IGisToolboxGroup*>(m_nodes[i]->Tag);
					if (group == item)
					{
						return true;
					}
				}
				return false;
			}

			void GisToolboxGroups::CopyTo(std::vector<IGisToolboxGroup*> &array_Renamed, int arrayIndex)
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
					(dynamic_cast<IGisToolboxGroup*>(node->Tag) != nullptr);
				});

				for (auto node : nodes)
				{
					array_Renamed.SetValue(dynamic_cast<IGisToolboxGroup*>(node->Tag), arrayIndex);
					arrayIndex++;
				}
			}

			int GisToolboxGroups::getCount() const
			{
				return m_nodes->Cast<TreeNode*>().Where([&] (std::any node)
				{
					(dynamic_cast<IGisToolboxGroup*>(node->Tag) != nullptr);
				})->Count();
			}

			bool GisToolboxGroups::getIsReadOnly() const
			{
				return m_nodes->IsReadOnly;
			}

			bool GisToolboxGroups::Remove(IGisToolboxGroup *item)
			{
				for (auto node : m_nodes)
				{
					if (dynamic_cast<IGisToolboxGroup*>(node->Tag) == item)
					{
						m_nodes->Remove(node);
						return true;
					}
				}
				return false;
			}

			IEnumerator<IGisToolboxGroup*> *GisToolboxGroups::GetEnumerator()
			{
				return new GroupEnumerator(m_nodes);
			}

			System::Collections::IEnumerator *GisToolboxGroups::IEnumerable_GetEnumerator()
			{
				return new GroupEnumerator(m_nodes);
			}

			GisToolboxGroups::GroupEnumerator::GroupEnumerator(TreeNodeCollection *nodes)
			{
				if (nodes == nullptr)
				{
					throw NullReferenceException();
				}
				m_nodes = nodes;
			}

			std::any GisToolboxGroups::GroupEnumerator::getIEnumerator_Current() const
			{
				return m_nodes[m_index]->Tag;
			}

			IGisToolboxGroup *GisToolboxGroups::GroupEnumerator::getCurrent() const
			{
				return static_cast<IGisToolboxGroup*>(m_nodes[m_index]->Tag);
			}

			bool GisToolboxGroups::GroupEnumerator::MoveNext()
			{
				do
				{
					m_index++;
					if (m_index == m_nodes->Count)
					{
						return false;
					}
					if (dynamic_cast<GisToolboxGroup*>(m_nodes[m_index]->Tag) != nullptr)
					{
						return true;
					}
				} while (true);
			}

			void GisToolboxGroups::GroupEnumerator::Reset()
			{
				m_index = -1;
			}

			GisToolboxGroups::GroupEnumerator::~GroupEnumerator()
			{
						delete m_nodes;
				// do nothing
			}
		}
	}
}
