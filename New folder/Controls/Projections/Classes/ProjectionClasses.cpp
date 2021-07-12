#include "ProjectionClasses.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{

			std::wstring CoordinateSystem::ToString()
			{
				return Territory::Name == L"" ? L"not defined" : Territory::Name;
			}

			CoordinateSystem::CoordinateSystem()
			{
				Dialects = std::vector<std::wstring>();
			}

			MapWinGIS::Extents *CoordinateSystem::getExtents() const
			{
				MapWinGIS::Extents *extents = new MapWinGIS::Extents();
				extents->SetBounds(this->Left, this->Bottom, 0.0, this->Right, this->Top, 0.0);
				return extents;
			}

			ProjectedCS *GeographicCS::ProjectionByCode(int pcsCode)
			{
				if (m_dctProjections == nullptr)
				{
					m_dctProjections = new Hashtable();
					for (auto pcs : Projections)
					{
						m_dctProjections->Add(pcs->Code, pcs);
					}
				}

				if (m_dctProjections->ContainsKey(pcsCode))
				{
					return std::any_cast<ProjectedCS*>(m_dctProjections[pcsCode]);
				}
				else
				{
					return nullptr;
				}
			}

			std::wstring Territory::ToString()
			{
				return this->Name == L"" ? L"not defined" : this->Name;
			}
		}
	}
}
