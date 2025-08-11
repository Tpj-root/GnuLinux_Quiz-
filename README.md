# GnuLinux_Quiz-
A simple interactive quiz game about GNU/Linux commands, where players answer multiple-choice questions, get instant feedback, and see their final score at the end.


I made all the questions and answers in JSON format, so you don’t need to rebuild — just replace the JSON file and your questions and answers will be updated.




### build

```
mkdir build && cd build && cmake .. && make
./LinuxGnuQuiz
```




pip install demjson3