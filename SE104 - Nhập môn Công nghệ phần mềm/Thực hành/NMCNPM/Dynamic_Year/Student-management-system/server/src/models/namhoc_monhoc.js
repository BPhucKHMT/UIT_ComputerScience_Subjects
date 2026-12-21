const Sequelize = require('sequelize');
module.exports = function(sequelize, DataTypes) {
  return sequelize.define('namhoc_monhoc', {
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
    }
  }, {
    sequelize,
    tableName: 'namhoc_monhoc',
    timestamps: false,
    indexes: [
      {
        name: "PRIMARY",
        unique: true,
        using: "BTREE",
        fields: [
          { name: "MaNamHoc" },
          { name: "MaMonHoc" },
        ]
      },
      {
        name: "MaMonHoc",
        using: "BTREE",
        fields: [
          { name: "MaMonHoc" },
        ]
      },
    ]
  });
};
