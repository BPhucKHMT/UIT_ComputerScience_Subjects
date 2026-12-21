const Sequelize = require('sequelize');
module.exports = function(sequelize, DataTypes) {
  return sequelize.define('namhoc_loaikiemtra', {
    MaNamHoc: {
      type: DataTypes.INTEGER,
      allowNull: false,
      primaryKey: true,
      references: {
        model: 'namhoc',
        key: 'MaNamHoc'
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
    }
  }, {
    sequelize,
    tableName: 'namhoc_loaikiemtra',
    timestamps: false,
    indexes: [
      {
        name: "PRIMARY",
        unique: true,
        using: "BTREE",
        fields: [
          { name: "MaNamHoc" },
          { name: "MaLoaiKiemTra" },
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
