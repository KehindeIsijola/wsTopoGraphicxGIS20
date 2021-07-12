#include "Groups.h"
#include "Legend.h"
#include "Group.h"
#include "globals.h"


namespace LegendControl
{

	Groups::Groups(Legend *leg)
	{
		//The next line MUST GO FIRST in the constructor
		m_Legend = leg;
		//The previous line MUST GO FIRST in the constructor	
	}

	int Groups::Add()
	{
		return m_Legend->AddGroup(L"New Group");
	}

	int Groups::Add(const std::wstring &Name)
	{
		return m_Legend->AddGroup(Name);
	}

	int Groups::Add(const std::wstring &Name, int Position)
	{
		return m_Legend->AddGroup(Name,Position);
	}

	bool Groups::Remove(int Handle)
	{
		return m_Legend->RemoveGroup(Handle);
	}

	int Groups::getCount() const
	{
		return m_Legend->getNumGroups();
	}

	LegendControl::Group *Groups::operator [](int Position)
	{
		if (Position >= 0 && Position < this->getCount())
		{
			return static_cast<Group*>(m_Legend->m_AllGroups[Position]);
		}
		else
		{
			globals::LastError = L"Invalid Group Position ( Must be >= 0 and < Count )";
			return nullptr;
		}
	}

	void Groups::Clear()
	{
		m_Legend->ClearGroups();
	}

	LegendControl::Group *Groups::ItemByPosition(int Position)
	{
		return this->operator[](Position);
	}

	LegendControl::Group *Groups::ItemByHandle(int Handle)
	{
		if (m_Legend->IsValidGroup(Handle))
		{
			return this->operator[](static_cast<int>(m_Legend->m_GroupPositions[Handle]));
		}
		else
		{
			globals::LastError = L"Invalid Group Handle";
			return nullptr;
		}
	}

	int Groups::PositionOf(int GroupHandle)
	{
		if (m_Legend->IsValidGroup(GroupHandle))
		{
			return static_cast<int>(m_Legend->m_GroupPositions[GroupHandle]);
		}
		else
		{
			globals::LastError = L"Invalid Group Handle";
			return -1;
		}
	}

	bool Groups::IsValidHandle(int Handle)
	{
		return m_Legend->IsValidGroup(Handle);
	}

	bool Groups::MoveGroup(int GroupHandle, int NewPos)
	{
		return m_Legend->MoveGroup(GroupHandle,NewPos);
	}

	void Groups::CollapseAll()
	{
		m_Legend->Lock();
		int i, count;

		count = getCount();
		for (i = 0; i < count; i++)
		{
			this->operator[](i)->setExpanded(false);
		}
		m_Legend->Unlock();
	}

	void Groups::ExpandAll()
	{
		m_Legend->Lock();
		int i, count;

		count = getCount();
		for (i = 0; i < count; i++)
		{
			this->operator[](i)->setExpanded(true);
		}
		m_Legend->Unlock();
	}
}
