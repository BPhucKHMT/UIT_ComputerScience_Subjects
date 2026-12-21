const Sequelize = require('sequelize');
module.exports = function(sequelize, DataTypes) {
  return sequelize.define('hesodiem_namhoc', {
    MaNamHoc: {
      type: DataTypes.INTEGER,
      allowNull: false,
      primaryKey: true,
      references: {
        model: 'namhoc',
        key: 'MaNamHoc'
      }
    },
    MaMonHoc: {
      type: DataTypes.INTEGER,
      allowNull: false,
      primaryKey: true,
      references: {
        model: 'monhoc',
        key: 'MaMonHoc'
      }
    },
    MaLoaiKiemTra: {
      type: DataTypes.INTEGER,
      allowNull: false,
      primaryKey: true,
      references: {
        model: 'loaikiemtra',
        key: 'MaLoaiKiemTra'
      }
    },
    HeSo: {
      type: DataTypes.FLOAT,
      allowNull: true
    }
  }, {
    sequelize,
    tableName: 'hesodiem_namhoc',
    timestamps: false,
    indexes: [
      {
        name: "PRIMARY",
        unique: true,
        using: "BTREE",
        fields: [
          { name: "MaNamHoc" },
          { name: "MaMonHoc" },
          { name: "MaLoaiKiemTra" },
        ]
      },
      {
        name: "MaMonHoc",
        using: "BTREE",
        fields: [
          { name: "MaMonHoc" },
        ]
      },
      {
        name: "MaLoaiKiemTra",
        using: "BTREE",
        fields: [
          { name: "MaLoaiKiemTra" },
        ]
      },
    ]
  });
};
