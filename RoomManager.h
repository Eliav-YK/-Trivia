#pragma once
#include <iostream>
#include <map>
#include <vector>
#include "Room.h"
#include "AllStructs.h"
class RoomManager
{
private:
	std::map<Room, RoomData> m_rooms;
public:
	RoomManager();
	void createRoom(LoggedUser User, RoomData Data);
	void deleteRoom(int id);
	unsigned int  getRoomState(int id);
	std::vector<RoomData> GetRoomsData();
	Room& getRoom(int id);
};