#include "IRequestHandler.h"
#include <iostream>
#include "JsonRequestPacketDeserializer.h"
#include "JsonResponsePacketSerializer.h"

RequestHandllerFactory::RequestHandllerFactory()
{
    m_LoginManager = LoginManager();  
    m_dataBase = sqliteDataBase();       
}