package main

import (
	"bytes"
	"encoding/json"
	"io"
	"net/http"

	"github.com/gin-gonic/gin"
)

type Transacao struct {
	Descricao string  `json:"descricao"`
	Valor     float64 `json:"valor"`
	Tipo      string  `json:"tipo"`
	Data      string  `json:"data"`
}

type Resumo struct {
	Entradas float64 `json:"entradas"`
	Saidas   float64 `json:"saidas"`
	Saldo    float64 `json:"saldo"`
	Status   string  `json:"status"`
}

var backendURL = "http://localhost:9090"

func main() {
	r := gin.Default()

	r.Static("/static", "./static")
	r.LoadHTMLGlob("templates/*")

	r.GET("/", func(c *gin.Context) {
		c.HTML(http.StatusOK, "index.html", nil)
	})

	r.GET("/api/resumo", func(c *gin.Context) {
		resp, err := http.Get(backendURL + "/api/resumo")
		if err != nil {
			c.JSON(http.StatusInternalServerError, gin.H{"erro": err.Error()})
			return
		}
		defer resp.Body.Close()

		body, _ := io.ReadAll(resp.Body)

		var resumo Resumo
		json.Unmarshal(body, &resumo)

		c.JSON(http.StatusOK, resumo)
	})

	r.POST("/api/transacao", func(c *gin.Context) {
		var t Transacao

		if err := c.BindJSON(&t); err != nil {
			c.JSON(http.StatusBadRequest, gin.H{"erro": err.Error()})
			return
		}

		data, _ := json.Marshal(t)

		http.Post(
			backendURL+"/api/transacao",
			"application/json",
			bytes.NewBuffer(data),
		)

		c.JSON(http.StatusOK, gin.H{
			"mensagem": "ok",
		})
	})

	r.Run(":3000")
}
