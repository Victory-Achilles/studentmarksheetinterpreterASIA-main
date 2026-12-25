CREATE FILE fileOutput1.txt;
MARKBOOKS;

CREATE MARKSHEET ms_ccp6114_tc2l({
    "student_id":"str",
    "student_name":"str",
    "student_quiz1":"int",
    "student_quiz2":"int",
    "student_quiz3":"int",
    "student_quiz4":"int",
    "student_quiz5":"int",
    "student_term_test":"int",
    "student_assignment":"int",
});

MARKSHEETS;

INSERT INTO ms_ccp6114_tc2l LOC 1 SET ["id1","name1",11,12,13,14,15,1,1];
INSERT INTO ms_ccp6114_tc2l LOC 2 SET ["id2","name2",21,22,23,24,25,2,2];
INSERT INTO ms_ccp6114_tc2l LOC 3 SET ["id3","name3",31,32,33,34,35,3,3];
INSERT INTO ms_ccp6114_tc2l LOC 4 SET ["id4","name4",41,42,43,44,45,4,4];

PRINT ms_ccp6114_tc2l;