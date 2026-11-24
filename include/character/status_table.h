// DONE:
#ifndef _STATUS_TABLE_H
#define _STATUS_TABLE_H

class Multiplier;

class StatusTable {
private:
  unsigned int hp, mp, atk, def, spa, spd, spe, lck;

public:
  StatusTable(); // default base status
  StatusTable(float hp, float mp, float atk, float def, float spa, float spd,
              float spe, float lck);
  void applyMult(const Multiplier& mult);

  unsigned int getHP() const;
  unsigned int getMP() const;
  unsigned int getAtk() const;
  unsigned int getDef() const;
  unsigned int getSpA() const;
  unsigned int getSpD() const;
  unsigned int getSpe() const;
  unsigned int getLck() const;

  void setHP(unsigned int hp);
  void setMP(unsigned int mp);
  void setAtk(unsigned int atk);
  void setDef(unsigned int def);
  void setSpA(unsigned int spa);
  void setSpD(unsigned int spd);
  void setSpe(unsigned int spe);
  void setLck(unsigned int lck);
};
#endif
