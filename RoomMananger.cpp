#include "RoomManager.h"
//std::map<Room, RoomData> m_rooms;
void RoomManager::createRoom(LoggedUser User, RoomData Data)
{
	std::vector<LoggedUser> users = { User };
	Room gameRoom(Data, users);
	this->m_rooms.insert({ gameRoom, Data });
}
void RoomManager::deleteRoom(int id)
{
	for (auto it = m_rooms.begin(); it != m_rooms.end(); ++it)
	{
		if (it->second.id == id)
		{
			m_rooms.erase(it);
			return;
		}
	}
	throw std::runtime_error("Faillure in finding the wanted room");
}
unsigned int  RoomManager::getRoomState(int id)

{
	for (auto it = m_rooms.begin(); it != m_rooms.end(); ++it)
	{
		if (it->second.id == id)
		{
			return it->second.isActive;
		}
	}
	throw std::runtime_error("Room does not exist");

}
std::vector<RoomData> RoomManager::GetRoomsData()
{
	std::vector<RoomData> RoomsData;
	for (auto it = m_rooms.begin(); it != m_rooms.end(); ++it)
	{
		if (it->second.isActive == true)
			RoomsData.push_back(it->second);
	}
	return RoomsData;
	throw std::runtime_error("Room does not exist");
}
Room& RoomManager::getRoom(int id)
{
	for (auto it = m_rooms.begin(); it != m_rooms.end(); ++it)
	{
		if (it->second.id == id)
		{
			return const_cast<Room&>(it->first); // turn it into refrence!
		}
	}
}
RoomManager::RoomManager()
{

}
//