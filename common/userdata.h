#ifndef USERDATA_H
#define USERDATA_H

#include <QString>

class UserData
{
public:
    UserData() {}
    UserData(QString name, int age) { m_name = name; m_age = age; }

    void setName(QString name) { m_name = name; }
    void setAge(int age) { m_age = age; }
    QString getName() { return m_name; }
    int getAge() { return m_age; }

private:
    QString m_name;
    int m_age;
};

#endif // USERDATA_H
