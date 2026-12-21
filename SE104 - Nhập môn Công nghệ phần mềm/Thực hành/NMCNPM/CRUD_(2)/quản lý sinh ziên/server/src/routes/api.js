import express from "express";
import apiController from "../controller/apiController.js";
import studentController from "../controller/studentController.js";
import classListController from "..//controller/classListController";
import semesterController from "../controller/semesterController";
// import gradeController from "../controller/gradeController" //fix sau
import testController from "../controller/testController";

import classController from "../controller/classController";
import subjectController from "../controller/subjectController";
import yearController from "../controller/yearController";
import getGradesController from '../controller/getGradesController.js';
import reportController from '../controller/reportController.js';
import gradesController from '../controller/gradesController.js';
import semesterReportController from '../controller/semesterReportController.js';
import subjectreportController from '../controller/subjectreportController.js'

const router = express.Router();

/**
 *
 * @param {*} app : express app
 */

const initApiRoutes = (app) => {
  //rest api CRUD
  //GET -- read , POST -- create , PUT - update , Delete - Delete
  router.get("/test-api", apiController.testApi);
  // router.post("/login", apiController.handleLogin);

  //CRUD student
  router.get("/student/read", studentController.readFunc);
  router.post("/student/create", studentController.createFunc);
  router.put("/student/update", studentController.updateFunc);
  router.delete("/student/delete", studentController.deleteFunc);

  //Danh sách lớp
  router.get("/classList/read/", classListController.readClassList);
  router.get("/classList/getById/:id", classListController.getClassListById);
  router.post("/classList/create", classListController.createClassList);
  router.put("/classList/update/:id", classListController.updateClassList);
  router.delete("/classList/delete/:id", classListController.deleteClassList);

  //grades
  router.get('/grades/subject-summary', gradesController.getSubjectSummary);
  //học kỳ
  router.get("/semester/read", semesterController.readSemester);
  router.get("/semester/getByID/:id", semesterController.getSemesterById);
  router.post("/semester/create", semesterController.createSemester);
  router.put("/semester/update/:id", semesterController.updateSemester);
  router.delete("/semester/delete/:id", semesterController.deleteSemester);

  // khối
  // router.get('/read', gradeController.readGrade);
  // router.get('/getByID/:id', gradeController.getGradeById);
  // router.post('/create', gradeController.createGrade);
  // router.put('/update/:id', gradeController.updateGrade);
  // router.delete('/delete/:id', gradeController.deleteGrade);

  //bài kiểm tra
  router.get("/test/read", testController.readTest);
  router.get("/test/getByID/:id", testController.getTestById);
  router.post("/test/create", testController.createTest);
  router.put("/test/update/:id", testController.updateTest);
  router.delete("/test/delete/:id", testController.deleteTest);

  //lớp
  router.get("/class/read", classController.readClass);
  router.get("/class/getById/:id", classController.getClassById);
  router.post("/class/create", classController.createClass);
  router.put("/class/update/:id", classController.updateClass);
  router.delete("/class/delete/:id", classController.deleteClass);

  // môn học
  router.get("/subject/read", subjectController.readSubject);
  router.get("/subject/getByID/:id", subjectController.getSubjectById);
  router.post("/subject/create", subjectController.createSubject);
  router.put("/subject/yearupdate/:id", subjectController.updateSubject);
  router.delete("/subject/delete/:id", subjectController.deleteSubject);

  //năm học
  router.get('/year/read', yearController.readSchoolYear);
  router.get('/year/getById/:id', yearController.getSchoolYearById);
  router.post('/year/create', yearController.createSchoolYear);
  router.put('/year/update/:id', yearController.updateSchoolYear);
  router.delete('/year/delete/:id', yearController.deleteSchoolYear);
  
  //report
  // API lấy báo cáo tổng kết môn học
  router.get('/report/subject-summary', gradesController.getSubjectSummary);
  router.get('/report/options', gradesController.getOptions);
  router.post('/report/add-score', gradesController.addScore);
  router.post('/report/delete-score', gradesController.deleteScore);
  router.post('/report/edit-score', gradesController.editScore);
  router.post('/report/semester-report', semesterReportController.tinhBaoCaoTongKetHocKy);
  router.post('/report/subject-report', subjectreportController.tinhBaoCaoTongKetMon);

  return app.use("/api/", router);
};

export default initApiRoutes;
