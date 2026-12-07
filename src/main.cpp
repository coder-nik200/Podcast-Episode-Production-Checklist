#include <iostream>
#include <string>
#include <fstream>
#include <cstring>
#include <new>
#include <limits>
#include <vector>
#include <list>
#include <algorithm>
#include <stdexcept>
#include <sstream>
#include <cstdio>
using namespace std;

const int MAX_EPISODES = 30;
const char DATA_FILE[] = "src/episodes_ca3.dat";
const char LEGACY_FILE[] = "src/episodes.dat";
const char BACKUP_FILE[] = "episodes_ca4_backup.dat";
const char CSV_FILE[] = "episodes_export.csv";


class EpisodeException : public runtime_error
{
public:
  EpisodeException(const string &message) : runtime_error(message) {}
};

template <typename T>
bool isInRange(T value, T minimum, T maximum)
{
  return value >= minimum && value <= maximum;
}

template <typename Container, typename Predicate>
int countMatching(const Container &items, Predicate condition)
{
  return static_cast<int>(count_if(items.begin(), items.end(), condition));
}

template <typename Container, typename Predicate>
auto findMatching(Container &items, Predicate condition)
    -> decltype(items.begin())
{
  return find_if(items.begin(), items.end(), condition);
}

template <typename T>
class RecordBox
{
private:
  vector<T> records;

public:
  void add(const T &value)
  {
    records.push_back(value);
  }

  void display() const
  {
    if (records.empty())
    {
      cout << "No activity recorded yet.\n";
      return;
    }

    for (typename vector<T>::const_iterator it = records.begin();
         it != records.end(); ++it)
      cout << *it << "\n";
  }
};

list<string> activityHistory;
RecordBox<string> sessionNotes;

void addHistory(const string &message)
{
  activityHistory.push_back(message);
  sessionNotes.add(message);

  if (activityHistory.size() > 20)
    activityHistory.pop_front();
}

struct LegacyDiskEpisode
{
  int id;
  char title[100];
  char host[50];
  char guest[50];
  float duration;
  char status;
};

struct FileHeader
{
  char magic[8];
  int version;
  int count;
};

struct DiskEpisode
{
  int id;
  char title[100];
  char host[50];
  char guest[50];
  float duration;
  char status;
  char type;
  int extraNumber;
  char extraText[40];
};

class EpisodeRecordAccess;

class Episode
{
protected:
  int id;
  string title;
  string host;
  string guest;
  float duration;
  char status;

  static int cnt;

public:
  Episode() : id(0), title(""), host(""), guest(""),
              duration(0), status('P')
  {
  }

  Episode(int x, string t = "Untitled",
          string h = "Not Assigned",
          string g = "Not Assigned",
          float d = 1.0, char s = 'P')
      : id(x), title(t), host(h), guest(g),
        duration(d), status(s)
  {
  }

  Episode(const Episode &e)
      : id(e.id), title(e.title), host(e.host), guest(e.guest),
        duration(e.duration), status(e.status)
  {
  }

  Episode &operator=(const Episode &e)
  {
    if (this != &e)
    {
      id = e.id;
      title = e.title;
      host = e.host;
      guest = e.guest;
      duration = e.duration;
      status = e.status;
    }
    return *this;
  }

  virtual ~Episode()
  {
  }

  inline int getId() const
  {
    return id;
  }

  inline float getDuration() const
  {
    return duration;
  }

  string getTitle() const { return title; }
  string getHost() const { return host; }
  string getGuest() const { return guest; }
  char getStatus() const { return status; }

  static int getCount()
  {
    return cnt;
  }

  static void setCount(int value)
  {
    cnt = value;
  }

  operator int() const
  {
    return id;
  }

  bool operator==(const Episode &e) const
  {
    return id == e.id;
  }

  bool operator<(const Episode &e) const
  {
    return duration < e.duration;
  }

  float operator+(const Episode &e) const
  {
    return duration + e.duration;
  }

  bool operator!() const
  {
    return status == 'P';
  }

  virtual char getType() const = 0;
  virtual void inputExtra() = 0;
  virtual void displayExtra() const = 0;
  virtual Episode *clone() const = 0;
  virtual int getExtraNumber() const = 0;
  virtual string getExtraText() const = 0;
  virtual void setExtra(int number, const string &text) = 0;

  void setCommon(int x, const string &t, const string &h,
                 const string &g, float d, char s)
  {
    id = x;
    title = t;
    host = h;
    guest = g;
    duration = d;
    status = s;
  }

  friend class EpisodeRecordAccess;
  friend ostream &operator<<(ostream &out, const Episode &e);
  friend istream &operator>>(istream &in, Episode &e);
};

int Episode::cnt = 0;

class AudioEpisode : public Episode
{
private:
  int bitrate;

public:
  AudioEpisode() : Episode(), bitrate(128)
  {
  }

  AudioEpisode(int x) : Episode(x), bitrate(128)
  {
  }

  AudioEpisode(int x, string t, string h, string g,
               float d, char s, int b)
      : Episode(x, t, h, g, d, s), bitrate(b)
  {
  }

  AudioEpisode(const AudioEpisode &e)
      : Episode(e), bitrate(e.bitrate)
  {
  }

  char getType() const
  {
    return 'A';
  }

  void inputExtra()
  {
    cout << "Enter audio bitrate (64-320 kbps): ";
    while (!(cin >> bitrate) || !isInRange(bitrate, 64, 320))
    {
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "Enter bitrate from 64 to 320: ";
    }
    cin.ignore(10000, '\n');
  }

  void displayExtra() const
  {
    cout << "Format: Audio\nBitrate: " << bitrate << " kbps\n";
  }

  Episode *clone() const
  {
    return new (nothrow) AudioEpisode(*this);
  }

  int getExtraNumber() const
  {
    return bitrate;
  }

  string getExtraText() const
  {
    return "";
  }

  void setExtra(int number, const string &)
  {
    bitrate = number;
  }
};

class VideoEpisode : public Episode
{
private:
  string resolution;

public:
  VideoEpisode() : Episode(), resolution("1080p")
  {
  }

  VideoEpisode(int x) : Episode(x), resolution("1080p")
  {
  }

  VideoEpisode(int x, string t, string h, string g,
               float d, char s, string r)
      : Episode(x, t, h, g, d, s), resolution(r)
  {
  }

  VideoEpisode(const VideoEpisode &e)
      : Episode(e), resolution(e.resolution)
  {
  }

  char getType() const
  {
    return 'V';
  }

  void inputExtra()
  {
    cout << "Enter video resolution (720p/1080p/4K): ";
    getline(cin, resolution);

    while (resolution != "720p" &&
           resolution != "1080p" && resolution != "4K")
    {
      cout << "Enter 720p, 1080p or 4K: ";
      getline(cin, resolution);
    }
  }

  void displayExtra() const
  {
    cout << "Format: Video\nResolution: " << resolution << "\n";
  }

  Episode *clone() const
  {
    return new (nothrow) VideoEpisode(*this);
  }

  int getExtraNumber() const
  {
    return 0;
  }

  string getExtraText() const
  {
    return resolution;
  }

  void setExtra(int, const string &text)
  {
    resolution = text;
  }
};

ostream &operator<<(ostream &out, const Episode &e)
{
  out << "\nEpisode ID: " << e.id
      << "\nTitle: " << e.title
      << "\nHost: " << e.host
      << "\nGuest: " << e.guest
      << "\nDuration: " << e.duration << " minutes"
      << "\nStatus: " << (e.status == 'P' ? "Pending" : "Completed")
      << "\n";
  e.displayExtra();
  out << "-----------------------------\n";
  return out;
}

istream &operator>>(istream &in, Episode &e)
{
  cout << "Enter Episode Title: ";
  getline(in, e.title);

  while (e.title.empty())
  {
    cout << "Title cannot be empty. Enter again: ";
    getline(in, e.title);
  }

  cout << "Enter Host Name: ";
  getline(in, e.host);

  while (e.host.empty())
  {
    cout << "Host cannot be empty. Enter again: ";
    getline(in, e.host);
  }

  cout << "Enter Guest Name: ";
  getline(in, e.guest);

  while (e.guest.empty())
  {
    cout << "Guest cannot be empty. Enter again: ";
    getline(in, e.guest);
  }

  cout << "Enter Duration in minutes: ";
  while (!(in >> e.duration) || !isInRange(e.duration, 1.0f, 1440.0f))
  {
    in.clear();
    in.ignore(10000, '\n');
    cout << "Enter duration from 1 to 1440: ";
  }

  cout << "Enter Status (P/C): ";
  in >> e.status;
  while (e.status != 'P' && e.status != 'p' &&
         e.status != 'C' && e.status != 'c')
  {
    cout << "Enter P or C: ";
    in >> e.status;
  }

  if (e.status == 'p')
    e.status = 'P';
  if (e.status == 'c')
    e.status = 'C';
  in.ignore(10000, '\n');

  return in;
}

void show(const Episode *e)
{
  if (e != nullptr)
    cout << *e;
}

void copyText(char destination[], int size, const string &source)
{
  strncpy(destination, source.c_str(), size - 1);
  destination[size - 1] = '\0';
}

void exportDisk(const Episode *e, DiskEpisode &r);

class EpisodeRecordAccess
{
public:
  static void exportData(const Episode *e, DiskEpisode &r)
  {
    r.id = e->id;
    copyText(r.title, 100, e->title);
    copyText(r.host, 50, e->host);
    copyText(r.guest, 50, e->guest);
    r.duration = e->duration;
    r.status = e->status;
    r.type = e->getType();
    r.extraNumber = e->getExtraNumber();
    copyText(r.extraText, 40, e->getExtraText());
  }

  static void importData(Episode *e, const DiskEpisode &r)
  {
    e->setCommon(r.id, r.title, r.host, r.guest, r.duration, r.status);
    e->setExtra(r.extraNumber, r.extraText);
  }
};

void exportDisk(const Episode *e, DiskEpisode &r)
{
  EpisodeRecordAccess::exportData(e, r);
}

Episode *makeEpisode(const DiskEpisode &r)
{
  Episode *e = nullptr;

  if (r.type == 'V')
    e = new (nothrow) VideoEpisode(r.id, r.title, r.host, r.guest,
                                   r.duration, r.status, r.extraText);
  else
    e = new (nothrow) AudioEpisode(r.id, r.title, r.host, r.guest,
                                   r.duration, r.status, r.extraNumber);

  return e;
}

bool saveAll(vector<Episode *> &episodes, int count)
{
  ofstream file(DATA_FILE, ios::out | ios::binary | ios::trunc);

  if (!file.is_open())
    return false;

  FileHeader header = {{'P', 'R', 'O', 'D', 'C', 'A', '3', '\0'}, 1, count};
  file.write((char *)&header, sizeof(header));

  for (int i = 0; i < count; i++)
  {
    DiskEpisode r;
    exportDisk(episodes[i], r);
    file.write((char *)&r, sizeof(r));
  }

  bool success = static_cast<bool>(file);
  file.close();
  return success;
}

bool loadCurrent(vector<Episode *> &episodes, int &count)
{
  ifstream file(DATA_FILE, ios::in | ios::binary);

  if (!file.is_open())
    return false;

  FileHeader header;
  file.read((char *)&header, sizeof(header));

  if (!file || strncmp(header.magic, "PRODCA3", 7) != 0 ||
      header.version != 1 || header.count < 0 ||
      header.count > MAX_EPISODES)
  {
    file.close();
    cout << "CA3 data file has an invalid header.\n";
    return false;
  }

  for (int i = 0; i < header.count; i++)
  {
    DiskEpisode r;
    if (!file.read((char *)&r, sizeof(r)))
    {
      cout << "CA3 data file is incomplete. Loaded records: "
           << count << "\n";
      break;
    }

    r.title[99] = '\0';
    r.host[49] = '\0';
    r.guest[49] = '\0';
    r.extraText[39] = '\0';

    Episode *loaded = makeEpisode(r);
    if (loaded == nullptr)
    {
      cout << "Memory allocation failed while loading records.\n";
      break;
    }
    episodes.push_back(loaded);
    count++;
  }

  file.close();
  return true;
}

void importLegacy(vector<Episode *> &episodes, int &count)
{
  ifstream file(LEGACY_FILE, ios::in | ios::binary);

  if (!file.is_open())
    return;

  LegacyDiskEpisode oldRecord;

  while (count < MAX_EPISODES &&
         file.read((char *)&oldRecord, sizeof(oldRecord)))
  {
    oldRecord.title[99] = '\0';
    oldRecord.host[49] = '\0';
    oldRecord.guest[49] = '\0';

    Episode *loaded = new (nothrow) AudioEpisode(
        oldRecord.id, oldRecord.title, oldRecord.host,
        oldRecord.guest, oldRecord.duration, oldRecord.status, 128);
    if (loaded == nullptr)
    {
      cout << "Memory allocation failed during CA2 import.\n";
      break;
    }
    episodes.push_back(loaded);
    count++;
  }

  file.close();

  if (count > 0)
  {
    cout << "Imported " << count
         << " legacy CA2 record(s) as audio episodes.\n";
    if (saveAll(episodes, count))
      cout << "CA3 data file created. Original CA2 file preserved.\n";
  }
}

int findEpisode(vector<Episode *> &episodes, int count, int id)
{
  if (count == 0)
    return -1;

  vector<Episode *>::iterator found = findMatching(
      episodes, [id](Episode *e)
      {
        return e->getId() == id;
      });

  if (found == episodes.end())
    return -1;

  return static_cast<int>(distance(episodes.begin(), found));
}

void addEpisode(vector<Episode *> &episodes, int &count)
{
  if (count >= MAX_EPISODES)
  {
    cout << "Episode storage is full.\n";
    return;
  }

  int id;
  cout << "Enter Episode ID: ";

  if (!(cin >> id))
  {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "Invalid ID.\n";
    return;
  }

  if (!isInRange(id, 1, 999999))
    throw EpisodeException("Episode ID must be between 1 and 999999.");

  if (findEpisode(episodes, count, id) != -1)
    throw EpisodeException("Episode ID already exists.");

  int type;
  cout << "Choose format: 1. Audio  2. Video: ";
  if (!(cin >> type) || (type != 1 && type != 2))
  {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "Invalid format.\n";
    return;
  }
  cin.ignore(10000, '\n');

  Episode *e = nullptr;

  if (type == 1)
    e = new (nothrow) AudioEpisode(id);
  else
    e = new (nothrow) VideoEpisode(id);

  if (e == nullptr)
  {
    cout << "Memory allocation failed. Episode was not added.\n";
    return;
  }

  cin >> *e;
  e->inputExtra();

  episodes.push_back(e);
  count++;

  if (saveAll(episodes, count))
  {
    cout << "Episode added and saved successfully.\n";
    addHistory("Added an episode");
  }
  else
  {
    count--;
    delete episodes.back();
    episodes.pop_back();
    cout << "Could not save the episode. Add operation cancelled.\n";
  }
}

void displayAll(vector<Episode *> &episodes, int count)
{
  if (count == 0)
  {
    cout << "No episodes available.\n";
    return;
  }

  for (int i = 0; i < count; i++)
    show(episodes[i]);

  cout << "Total Episodes: " << count << "\n";
}

void searchEpisode(vector<Episode *> &episodes, int count)
{
  int id;
  cout << "Enter Episode ID to search: ";

  if (!(cin >> id))
  {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "Invalid ID.\n";
    return;
  }

  ifstream file(DATA_FILE, ios::in | ios::binary);
  if (!file.is_open())
  {
    cout << "Unable to open CA3 data file.\n";
    return;
  }

  FileHeader header;
  file.read((char *)&header, sizeof(header));
  int found = -1;

  int records = header.count;
  if (records > count)
    records = count;

  for (int i = 0; i < records; i++)
  {
    DiskEpisode r;
    file.seekg(sizeof(FileHeader) + i * sizeof(DiskEpisode), ios::beg);

    if (file.read((char *)&r, sizeof(r)) && r.id == id)
    {
      found = i;
      break;
    }
  }

  file.close();

  if (found >= 0)
    show(episodes[found]);
  else
    throw EpisodeException("Episode not found.");
}

void updateEpisode(vector<Episode *> &episodes, int count)
{
  int id;
  cout << "Enter Episode ID to update: ";

  if (!(cin >> id))
  {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "Invalid ID.\n";
    return;
  }

  int index = findEpisode(episodes, count, id);

  if (index == -1)
    throw EpisodeException("Episode not found.");

  cout << "\nCurrent details:\n";
  show(episodes[index]);

  char confirm;
  cout << "Do you want to update this episode? (Y/N): ";
  cin >> confirm;

  if (confirm != 'Y' && confirm != 'y')
  {
    cout << "Update cancelled.\n";
    return;
  }

  cin.ignore(10000, '\n');

  Episode *updated = episodes[index]->clone();
  if (updated == nullptr)
  {
    cout << "Memory allocation failed. Update cancelled.\n";
    return;
  }
  cin >> *updated;
  updated->inputExtra();

  DiskEpisode r;
  exportDisk(updated, r);

  fstream file(DATA_FILE, ios::in | ios::out | ios::binary);
  if (!file.is_open())
  {
    delete updated;
    cout << "Unable to open CA3 data file.\n";
    return;
  }

  FileHeader header;
  file.read((char *)&header, sizeof(header));

  file.clear();
  file.seekp(sizeof(FileHeader) + index * sizeof(DiskEpisode), ios::beg);
  file.write((char *)&r, sizeof(r));

  bool success = static_cast<bool>(file);
  file.close();

  if (success)
  {
    delete episodes[index];
    episodes[index] = updated;
    cout << "Episode updated successfully.\n";
    addHistory("Updated an episode");
  }
  else
  {
    delete updated;
    cout << "Update failed. Original episode retained in memory.\n";
  }
}

void deleteEpisode(vector<Episode *> &episodes, int &count)
{
  int id;
  cout << "Enter Episode ID to delete: ";

  if (!(cin >> id))
  {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "Invalid ID.\n";
    return;
  }

  int index = findEpisode(episodes, count, id);

  if (index == -1)
    throw EpisodeException("Episode not found.");

  cout << "\nSelected episode:\n";
  show(episodes[index]);

  char confirm;
  cout << "Are you sure you want to delete it? (Y/N): ";
  cin >> confirm;

  if (confirm != 'Y' && confirm != 'y')
  {
    cout << "Delete cancelled.\n";
    return;
  }

  Episode *removed = episodes[index];

  for (int i = index; i < count - 1; i++)
    episodes[i] = episodes[i + 1];

  episodes.pop_back();
  count--;

  if (saveAll(episodes, count))
  {
    delete removed;
    cout << "Episode deleted successfully.\n";
    addHistory("Deleted an episode");
  }
  else
  {
    episodes.insert(episodes.begin() + index, removed);
    count++;
    cout << "Delete failed. Original episode restored.\n";
  }
}

void filePointerInformation()
{
  fstream file(DATA_FILE, ios::in | ios::out | ios::binary);

  if (!file.is_open())
  {
    cout << "CA3 data file is not available yet.\n";
    return;
  }

  cout << "Initial get pointer: " << file.tellg() << "\n";
  cout << "Initial put pointer: " << file.tellp() << "\n";

  file.seekg(0, ios::end);
  cout << "File size using tellg(): " << file.tellg() << " bytes\n";

  file.clear();
  file.seekp(0, ios::end);
  cout << "End position using tellp(): " << file.tellp() << " bytes\n";

  file.close();
}

void demonstrateOperators(vector<Episode *> &episodes, int count)
{
  if (count == 0)
  {
    cout << "Add an episode first.\n";
    return;
  }

  cout << "\nOperator demonstration using the first episode:\n";
  cout << "Class-to-basic conversion (ID): "
       << static_cast<int>(*episodes[0]) << "\n";
  cout << "Unary ! (episode is pending): "
       << (!(*episodes[0]) ? "Yes" : "No") << "\n";

  if (count >= 2)
  {
    cout << "Equality operator (same ID): "
         << ((*episodes[0] == *episodes[1]) ? "Equal" : "Not equal")
         << "\n";
    cout << "Less-than operator (duration): "
         << ((*episodes[0] < *episodes[1]) ? "First is shorter" : "First is not shorter")
         << "\n";
    cout << "Addition operator (combined duration): "
         << (*episodes[0] + *episodes[1]) << " minutes\n";
  }

  AudioEpisode converted = 999;
  cout << "Basic-to-class conversion created AudioEpisode ID: "
       << converted.getId() << "\n";
}


template <typename T>
void sortEpisodes(vector<T *> &episodes)
{
  sort(episodes.begin(), episodes.end(),
       [](T *first, T *second)
       {
         return *first < *second;
       });
}

bool copyBinaryFile(const char *sourceName, const char *destinationName)
{
  ifstream source(sourceName, ios::binary);
  if (!source.is_open())
    return false;

  ofstream destination(destinationName, ios::binary | ios::trunc);
  if (!destination.is_open())
    return false;

  destination << source.rdbuf();
  bool success = source.good() || source.eof();
  success = success && static_cast<bool>(destination);
  source.close();
  destination.close();
  return success;
}

bool validCA3File(const char *fileName)
{
  ifstream file(fileName, ios::binary);
  if (!file.is_open())
    return false;

  FileHeader header;
  file.read((char *)&header, sizeof(header));

  if (!file || strncmp(header.magic, "PRODCA3", 7) != 0 ||
      header.version != 1 || header.count < 0 ||
      header.count > MAX_EPISODES)
    return false;

  for (int i = 0; i < header.count; i++)
  {
    DiskEpisode record;
    if (!file.read((char *)&record, sizeof(record)))
      return false;
  }

  return true;
}

void createBackup()
{
  if (!validCA3File(DATA_FILE))
    throw EpisodeException("Current CA3 data file is missing or invalid.");

  if (!copyBinaryFile(DATA_FILE, BACKUP_FILE))
    throw EpisodeException("Could not create the binary backup.");

  cout << "Backup created: " << BACKUP_FILE << "\n";
  addHistory("Created binary backup");
}

void restoreBackup(vector<Episode *> &episodes, int &count)
{
  if (!validCA3File(BACKUP_FILE))
    throw EpisodeException("Backup file is missing or invalid.");

  char confirm;
  cout << "Restore backup and replace current data? (Y/N): ";
  cin >> confirm;

  if (confirm != 'Y' && confirm != 'y')
  {
    cout << "Restore cancelled.\n";
    return;
  }

  const char TEMP_FILE[] = "episodes_ca4_restore.tmp";

  if (!copyBinaryFile(BACKUP_FILE, TEMP_FILE))
    throw EpisodeException("Could not prepare the restore file.");

  if (!validCA3File(TEMP_FILE))
  {
    remove(TEMP_FILE);
    throw EpisodeException("Backup validation failed. Current data was not changed.");
  }

  if (rename(TEMP_FILE, DATA_FILE) != 0)
  {
    remove(TEMP_FILE);
    throw EpisodeException("Restore file could not be renamed. Current data was retained.");
  }

  for (size_t i = 0; i < episodes.size(); i++)
    delete episodes[i];

  episodes.clear();
  count = 0;

  if (!loadCurrent(episodes, count))
    throw EpisodeException("Backup was restored, but records could not be reloaded.");

  Episode::setCount(count);
  cout << "Backup restored successfully.\n";
  addHistory("Restored binary backup");
}

string csvField(const string &value)
{
  string result = "\"";
  for (size_t i = 0; i < value.size(); i++)
  {
    if (value[i] == '"')
      result += "\"\"";
    else
      result += value[i];
  }
  result += "\"";
  return result;
}

void exportCSV(const vector<Episode *> &episodes)
{
  ofstream file(CSV_FILE);
  if (!file.is_open())
    throw EpisodeException("Could not open the CSV export file.");

  file << "ID,Title,Host,Guest,Duration,Status,Format,Audio Bitrate,Video Resolution\n";

  for (size_t i = 0; i < episodes.size(); i++)
  {
    Episode *e = episodes[i];
    file << e->getId() << ","
         << csvField(e->getTitle()) << ","
         << csvField(e->getHost()) << ","
         << csvField(e->getGuest()) << ","
         << e->getDuration() << ","
         << (e->getStatus() == 'P' ? "Pending" : "Completed") << ","
         << (e->getType() == 'A' ? "Audio" : "Video") << ",";

    if (e->getType() == 'A')
      file << e->getExtraNumber() << ",";
    else
      file << "," << csvField(e->getExtraText());

    file << "\n";
  }

  if (!file)
    throw EpisodeException("An error occurred while writing the CSV file.");

  file.close();
  cout << "CSV exported successfully: " << CSV_FILE << "\n";
  addHistory("Exported episode data to CSV");
}

void showSTLReports(vector<Episode *> &episodes)
{
  if (episodes.empty())
  {
    cout << "No episodes available for STL operations.\n";
    return;
  }

  sortEpisodes(episodes);
  cout << "\nEpisodes sorted by duration (shortest first):\n";
  displayAll(episodes, static_cast<int>(episodes.size()));

  int pending = countMatching(
      episodes, [](Episode *e)
      {
        return !(*e);
      });

  int completed = countMatching(
      episodes, [](Episode *e)
      {
        return e->getStatus() == 'C';
      });

  cout << "Pending episodes: " << pending << "\n";
  cout << "Completed episodes: " << completed << "\n";
  addHistory("Sorted episodes and displayed STL counts");
}

void displayActivityHistory()
{
  if (activityHistory.empty())
  {
    cout << "No activity recorded yet.\n";
    return;
  }

  cout << "\nRecent activity (list):\n";
  for (list<string>::const_iterator it = activityHistory.begin();
       it != activityHistory.end(); ++it)
    cout << "- " << *it << "\n";

  cout << "\nSession record (class template):\n";
  sessionNotes.display();
}

int main()
{
  vector<Episode *> episodes;
  int count = 0;
  int choice = 0;

  try
  {
    if (!loadCurrent(episodes, count))
      importLegacy(episodes, count);
  }
  catch (const exception &error)
  {
    cout << "Startup error: " << error.what() << "\n";
  }

  Episode::setCount(count);

  do
  {
    cout << "\n===== PRODCAST EPISODE PRODUCTION CHECKLIST =====\n";
    cout << "1. Add Episode\n";
    cout << "2. Display All Episodes\n";
    cout << "3. Search Episode\n";
    cout << "4. Update Episode\n";
    cout << "5. Delete Episode\n";
    cout << "6. Demonstrate Operators and Type Conversion\n";
    cout << "7. File Pointer Information\n";
    cout << "8. Sort Episodes and Count Status (STL)\n";
    cout << "9. Create Backup\n";
    cout << "10. Restore Backup\n";
    cout << "11. Export Episodes to CSV\n";
    cout << "12. Display Activity History\n";
    cout << "13. Exit\n";
    cout << "Enter your choice: ";

    if (!(cin >> choice))
    {
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "Invalid input. Enter a number.\n";
      continue;
    }

    try
    {
      switch (choice)
      {
      case 1:
        addEpisode(episodes, count);
        Episode::setCount(count);
        break;

      case 2:
        displayAll(episodes, count);
        break;

      case 3:
        searchEpisode(episodes, count);
        break;

      case 4:
        updateEpisode(episodes, count);
        break;

      case 5:
        deleteEpisode(episodes, count);
        Episode::setCount(count);
        break;

      case 6:
        demonstrateOperators(episodes, count);
        break;

      case 7:
        filePointerInformation();
        break;

      case 8:
        showSTLReports(episodes);
        break;

      case 9:
        createBackup();
        break;

      case 10:
        restoreBackup(episodes, count);
        break;

      case 11:
        exportCSV(episodes);
        break;

      case 12:
        displayActivityHistory();
        break;

      case 13:
        cout << "Exiting program...\n";
        break;

      default:
        throw EpisodeException("Invalid menu choice. Select 1 to 13.");
      }
    }
    catch (const EpisodeException &error)
    {
      cout << "Project error: " << error.what() << "\n";
    }
    catch (const exception &error)
    {
      cout << "Unexpected error: " << error.what() << "\n";
    }

  } while (choice != 13);

  for (size_t i = 0; i < episodes.size(); i++)
    delete episodes[i];

  episodes.clear();
  return 0;
}
