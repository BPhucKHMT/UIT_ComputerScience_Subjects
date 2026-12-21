const Sequelize = require('sequelize');
module.exports = function(sequelize, DataTypes) {
  return sequelize.define('thamso_namhoc', {
    TenThamSo: {
      type: DataTypes.STRING(100),
      allowNull: false,
      primaryKey: true
    },
    MaNamHoc: {
      type: DataTypes.INTEGER,
      allowNull: false,
      primaryKey: true,
      references: {
        model: 'namhoc',
        key: 'MaNamHoc'
      }
    },
    GiaTri: {
      type: DataTypes.STRING(255),
      allowNull: true
    }
  }, {
    sequelize,
    tableName: 'thamso_namhoc',
    timestamps: false,
    indexes: [
      {
        name: "PRIMARY",
        unique: true,
        using: "BTREE",
        fields: [
          { name: "TenThamSo" },
          { name: "MaNamHoc" },
        ]
      },
      {
        name: "MaNamHoc",
        using: "BTREE",
        fields: [
          { name: "MaNamHoc" },
        ]
      },
    ]
  });
};
